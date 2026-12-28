#include "Game/Actor/Action/actionSiteBossLswordAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

SiteBossLswordAttack::SiteBossLswordAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SiteBossLswordAttack::~SiteBossLswordAttack() = default;

bool SiteBossLswordAttack::isFinished() const {
    return isFinishedAS(0, 0);
}

bool SiteBossLswordAttack::isChangeable() const {
    return true;
}

bool SiteBossLswordAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossLswordAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void SiteBossLswordAttack::leave_() {
    auto* actor = mActor;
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
    ai::setEquippedWeaponPendingData(actor, 0, &data);
    if (auto* object = mActor->getChemicalObject(1))
        object->setElementEnabled(false);
    ai::clearBoneControlLookAtPosFlag10Maybe(mActor);
}

void SiteBossLswordAttack::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mNearMoveSpeed_s, "NearMoveSpeed");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mFarMoveSpeed_s, "FarMoveSpeed");
    getStaticParam(&mIsIgnoreCancelAttack_s, "IsIgnoreCancelAttack");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void SiteBossLswordAttack::calc_() {
    ksys::act::ai::Action::calc_();
}

void SiteBossLswordAttack::dampMoveVelocity(f32 ratio) {
    if (auto* cc = mActor->getCharacterController())
        act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mGravity, ratio);
}

void SiteBossLswordAttack::calcMoveOffset(sead::Vector3f* offset) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    const auto up = sead::Vector3f::ey;
    const auto pos = mActor->getMtx().getTranslation();
    auto to_target = *mTargetPos_d;
    to_target -= pos;
    *offset = cc->getVelocity() * (1.0f / 30.0f);
    f32 speed = sead::Mathf::sqrt(offset->x * offset->x + offset->z * offset->z);
    const f32 vertical_speed = sead::Mathf::abs(offset->y);
    ksys::VFR::multiply(offset, *mPosReduceRatio_s);

    if (ai::checkASHoldEventActive(mActor, 41, nullptr, 0, 0)) {
        sead::Vector3f horizontal;
        ksys::util::projectOnPlane(&horizontal, to_target, up);
        const f32 distance =
            sead::Mathf::sqrt(horizontal.x * horizontal.x + horizontal.z * horizontal.z);
        // The projected vector is normalized too, but movement uses the full target direction.
        horizontal.normalize();
        auto dir = to_target;
        dir.normalize();

        const f32 step = speed * (1.0f - *mPosReduceRatio_s);
        if (distance >= 0.0f && distance <= *mNearDist_s) {
            const f32 near_speed = *mNearMoveSpeed_s;
            ksys::VFR::lerp(&speed, near_speed, 0.3f);
        } else if (distance >= *mFarDist_s) {
            sead::Mathf::chase(&speed, *mFarMoveSpeed_s,
                               step * ksys::VFR::instance()->getDeltaFrame());
        } else {
            sead::Mathf::chase(&speed, 0.0f, step * ksys::VFR::instance()->getDeltaFrame());
        }
        dir *= speed;
        *offset = dir * ksys::VFR::instance()->getDeltaFrame();
    }

    if (to_target.y <= -0.3f || to_target.y >= 0.1f) {
        const f32 max_delta = sead::Mathf::clamp(vertical_speed * 1.07f, 0.05f, 0.15f);
        ksys::VFR::lerp(&offset->y, to_target.y, 0.1f, max_delta, 0.01f);
    }
}

s32 SiteBossLswordAttack::getAttackAttr() {
    return 0x100;
}

s32 SiteBossLswordAttack::getAttackPower() {
    s32 num_dead_blights = act::getNumberOfDeadBlights();
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor)) {
        const u32 scale_type = boss->mStrengthScaleType & ~3u;
        if (scale_type == 4)
            num_dead_blights = 3;
        else if (scale_type == 8)
            num_dead_blights = 4;
    }
    return *mAttackPower_s + *mAddAttackPower_s * num_dead_blights;
}

s32 SiteBossLswordAttack::getAtMinDamage() {
    return *mAtMinDamage_s;
}

}  // namespace uking::action
