#include "Game/Actor/Action/actionGanonWeaponNearAttack.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadStringUtil.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actLastBoss.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

namespace {
void endWeaponAttack(ksys::act::Actor* actor, s32 weapon_idx) {
    ksys::act::WeaponBase::PendingData data;
    data.action_arg = 0;
    data.value = 1.0f;
    data.rate = 1.0f;
    data.dir_type = -1;
    data.flag = false;
    data.attack_flag0 = 1;
    data.attack_flag1 = 1;
    data.attack_flag2 = 0;
    data.attack_flag3 = 1;
    data.attack_flag4 = false;
    data.action = 1;
    uking::ai::setEquippedWeaponPendingData(actor, weapon_idx, &data);
}
}  // namespace

GanonWeaponNearAttack::GanonWeaponNearAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GanonWeaponNearAttack::~GanonWeaponNearAttack() = default;

bool GanonWeaponNearAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool GanonWeaponNearAttack::isFinished() const {
    return isFinishedAS(0, 0) || ksys::act::ai::ActionBase::isFinished();
}

void GanonWeaponNearAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mFlags.set(Flag::Changeable);
    if (auto* boss = sead::DynamicCast<uking::act::LastBoss>(mActor))
        boss->mStateFlags.setBit(9);
    mBeforeAttackStart = true;
    mAttackHit = false;
    mCancelRequested = false;
    mLookAtHoldStarted = false;
}

inline void GanonWeaponNearAttack::clearLookAt() {
    uking::ai::clearBoneControlLookAtPosFlag10Maybe(mActor);
    uking::ai::setBoneControlOffsetAngleLR(mActor, 0.0f, false);
    uking::ai::setBoneControlOffsetAngleUD(mActor, 0.0f, false);
}

void GanonWeaponNearAttack::leave_() {
    for (s32 i = 0; i < 4; ++i)
        endWeaponAttack(mActor, i);
    uking::ai::resumeActorBoneControl(mActor);
    clearLookAt();
    if (auto* boss = sead::DynamicCast<uking::act::LastBoss>(mActor))
        boss->mStateFlags.resetBit(9);
}

void GanonWeaponNearAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtkMinPower_s, "AtkMinPower");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mAttackCancelDist_s, "AttackCancelDist");
    getStaticParam(&mAttackCancelAng_s, "AttackCancelAng");
    getStaticParam(&mBattleNodeOffsetLR_s, "BattleNodeOffsetLR");
    getStaticParam(&mBattleNodeOffsetUD_s, "BattleNodeOffsetUD");
    getStaticParam(&mIsGuardPierce_s, "IsGuardPierce");
    getStaticParam(&mIsGuardBreak_s, "IsGuardBreak");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: Clang places the AS event string in a different stack slot and schedules
// the XZ distance and facing calculations differently, using different vector registers.
void GanonWeaponNearAttack::calc_() {
    uking::ai::notifyPlayerJustAvoidOnAttackAS(mActor, 0, *mJustAvoidSideDist_s + 7.0f,
                                               *mJustAvoidBackDist_s + 7.0f, *mJustAvoidAngle_s);
    uking::ai::setBoneControlLookAtPosWithFlags(mActor, *mTargetPos_d, true, true);
    uking::ai::setBoneControlOffsetAngleLR(mActor, *mBattleNodeOffsetLR_s, false);
    uking::ai::setBoneControlOffsetAngleUD(mActor, *mBattleNodeOffsetUD_s, false);
    if (auto* cc = mActor->getCharacterController()) {
        cc->setVelocity(cc->mGravity);
        cc->setAngularVelocity(sead::Vector3f::zero);
    }

    sead::SafeString as_name;
    if (uking::ai::checkASAttackEventStart(mActor, &as_name, 0, 0) ||
        uking::ai::checkASTriggerEvent(mActor, 0x51, &as_name, 0, 0)) {
        onAttackStart(as_name);
        mBeforeAttackStart = false;
        mAttackHit = false;
    } else if (uking::ai::checkASAttackEventEnd(mActor, &as_name, 0, 0)) {
        onAttackEnd(as_name);
        if (!mAttackHit)
            mCancelRequested = true;
    }

    if (!mLookAtHoldStarted && uking::ai::checkASHoldEventActive(mActor, 0x12, nullptr, 0, 0))
        mLookAtHoldStarted = true;
    if (mLookAtHoldStarted && uking::ai::checkASHoldEventEnd(mActor, 0x12, nullptr, 0, 0))
        clearLookAt();

    if (!mAttackHit) {
        mAttackHit = uking::act::hasAttackInfo(mActor);
        if (mBeforeAttackStart) {
            const auto& mtx = mActor->getMtx();
            const auto pos = mtx.getTranslation();
            const auto& target = *mTargetPos_d;
            const f32 dist_sq =
                sead::Mathf::square(pos.x - target.x) + sead::Mathf::square(pos.z - target.z);
            // The facing test uses the full, unnormalised offset, unlike the XZ range check.
            mCancelRequested =
                dist_sq >= sead::Mathf::square(*mAttackCancelDist_s) ||
                !((target - pos).dot(mtx.getBase(2)) >= sead::Mathf::cos(*mAttackCancelAng_s));
        }
    }

    if ((uking::act::isPlayerDamageOrDeathActionActiveMaybe() || mCancelRequested) &&
        uking::ai::checkASHoldEventActive(mActor, 2, nullptr, 0, 0))
        setFinished();
    if (isFinishedAS(0, 0))
        setFinished();
}

inline s32 GanonWeaponNearAttack::getAttackWeaponIndex(const sead::SafeString& as_name) const {
    sead::FixedSafeString<64> token;
    uking::ai::getSecondCommaToken(&token, as_name);
    if (token.isEmpty())
        return *mWeaponIdx_s;

    s32 index = 0;
    sead::StringUtil::tryParseS32(&index, token, sead::StringUtil::CardinalNumber::BaseAuto);
    return index;
}

// NON_MATCHING: Clang shares the attribute calculation and guard-pierce test between the
// configured and parsed slots. It also keeps the explicit mask on the shift count, which
// is implicit in the original 32-bit shift.
void GanonWeaponNearAttack::onAttackStart(const sead::SafeString& as_name) {
    const s32 index = getAttackWeaponIndex(as_name);
    // AtAttr selects a bit within a single 32-bit attack mask.
    u32 type = 1u << (u32(*mAtAttr_s) & 0x1f);
    if (*mIsGuardPierce_s)
        type |= 8;
    else if (*mIsGuardBreak_s)
        type |= 0x100;
    uking::ai::attackWithDirTypeString(mActor, index, s32(type), &as_name, nullptr, *mAtkMinPower_s,
                                       1, 0, 1, static_cast<f32>(*mAttackPower_s), 1.0f);
}

// NON_MATCHING: Clang shares the PendingData initialisation between both weapon index
// paths and places the data in a different stack slot once the token is out of scope.
void GanonWeaponNearAttack::onAttackEnd(const sead::SafeString& as_name) {
    const s32 index = getAttackWeaponIndex(as_name);
    endWeaponAttack(mActor, index);
}

}  // namespace uking::action
