#include "Game/Actor/Action/actionChuchuPreAttack.h"

#include <math/seadVector.h>
#include <prim/seadFormatPrint.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::action {

ChuchuPreAttack::ChuchuPreAttack(const InitArg& arg) : GelJumpBase(arg) {}

ChuchuPreAttack::~ChuchuPreAttack() = default;

bool ChuchuPreAttack::init_(sead::Heap* heap) {
    return GelJumpBase::init_(heap);
}

void ChuchuPreAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    GelJumpBase::enter_(params);
    mIsDamaged = false;
    uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);
    if (!mSubAS_s.isEmpty())
        playAS(mSubAS_s.cstr(), false, 0, *mSubASSlot_s, -1.0f);
}

void ChuchuPreAttack::leave_() {
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
    if (!mLeaveSubAS_s.isEmpty())
        playAS(mLeaveSubAS_s.cstr(), true, 0, *mSubASSlot_s, -1.0f);
    GelJumpBase::leave_();
}

void ChuchuPreAttack::loadParams_() {
    GelJumpBase::loadParams_();
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mHitImpactForceSmallSwordS_s, "HitImpactForceSmallSwordS");
    getStaticParam(&mHitImpactForceSmallSwordL_s, "HitImpactForceSmallSwordL");
    getStaticParam(&mHitImpactForceLargeSwordS_s, "HitImpactForceLargeSwordS");
    getStaticParam(&mHitImpactForceLargeSwordL_s, "HitImpactForceLargeSwordL");
    getStaticParam(&mHitImpactForceSpearS_s, "HitImpactForceSpearS");
    getStaticParam(&mHitImpactForceSpearL_s, "HitImpactForceSpearL");
    getStaticParam(&mPosReduceRatioByDamage_s, "PosReduceRatioByDamage");
    getStaticParam(&mDamageAS_s, "DamageAS");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
    getStaticParam(&mDamageSubAS_s, "DamageSubAS");
}

void ChuchuPreAttack::calc_() {
    auto* cc = mActor->getCharacterController();

    if (mIsDamaged) {
        if (isFinishedAS(0, 0) || uking::act::isBgGroundHit(mActor, false)) {
            playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
            if (!mSubAS_s.isEmpty())
                playAS(mSubAS_s.cstr(), false, 0, *mSubASSlot_s, -1.0f);
            mIsDamaged = false;
        }

        if (cc)
            uking::act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mLinearVelocity,
                                                                      *mPosReduceRatioByDamage_s);
    } else {
        GelJumpBase::calc_();
    }

    if (isFinished() || isFailed())
        return;

    auto* actor = mActor;
    auto* damage_mgr = uking::act::getDamageMgrDerived(actor);
    if (!damage_mgr)
        return;

    const s32 damage_type = damage_mgr->getDamageType();
    const bool is_blown_off = damage_type == 1 || damage_type == 2 || damage_type == 5;
    if (is_blown_off && cc != nullptr) {
        sead::Vector3f impact_dir;
        uking::ai::getDamageImpactDir(&impact_dir, mActor, damage_mgr);

        const f32* hit_impact_force_s;
        if (auto* dmg_mgr = uking::act::getDamageMgrDerived(mActor)) {
            switch (dmg_mgr->getReactionType()) {
            case 2:
                if (uking::act::isLargeHitImpactDamageTypeMaybe(dmg_mgr->getDamageType()))
                    hit_impact_force_s = mHitImpactForceSpearL_s;
                else
                    hit_impact_force_s = mHitImpactForceSpearS_s;
                break;
            case 1:
                if (uking::act::isLargeHitImpactDamageTypeMaybe(dmg_mgr->getDamageType()))
                    hit_impact_force_s = mHitImpactForceLargeSwordL_s;
                else
                    hit_impact_force_s = mHitImpactForceLargeSwordS_s;
                break;
            default:
                if (uking::act::isLargeHitImpactDamageTypeMaybe(dmg_mgr->getDamageType()))
                    hit_impact_force_s = mHitImpactForceSmallSwordL_s;
                else
                    hit_impact_force_s = mHitImpactForceSmallSwordS_s;
                break;
            }
        } else {
            hit_impact_force_s = mHitImpactForceSmallSwordS_s;
        }

        sead::Vector3f velocity;
        uking::ai::calcVelocityPlusImpulse(&velocity, actor, &impact_dir, *hit_impact_force_s);
        sead::Vector3f move_velocity = velocity;
        const f32 speed = move_velocity.normalize();
        uking::act::setCharacterControllerMoveSpeedAndVelocity(cc, move_velocity, speed);

        mIsDamaged = true;
        playAS(mDamageAS_s.cstr(), false, 0, 0, -1.0f);
        if (!mDamageSubAS_s.isEmpty())
            playAS(mDamageSubAS_s.cstr(), false, 0, *mSubASSlot_s, -1.0f);
    }
}

// NON_MATCHING: the inlined sead::PrintFormatter::operator,(u32) of our sead headers reserves a
// larger scratch buffer for the format mark than the one in the original, so the local string,
// the formatter and the returned sound handle end up at different stack offsets. The sequence
// of operations is otherwise identical.
void ChuchuPreAttack::emitPreJumpAttackSound(u32 index) {
    sead::FixedSafeString<32> name;
    (sead::StringCutOffPrintFormatter(&name) << "PreJumpAttack%d", index).flush();
    ksys::snd::searchAndEmitSLink(mActor, name.cstr(), false);
}

}  // namespace uking::action
