#include "Game/Actor/Action/actionForkSetJustAvoid.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

ForkSetJustAvoid::ForkSetJustAvoid(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkSetJustAvoid::~ForkSetJustAvoid() = default;

bool ForkSetJustAvoid::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkSetJustAvoid::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkSetJustAvoid::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkSetJustAvoid::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidAngleL_s, "JustAvoidAngleL");
    getStaticParam(&mJustAvoidAngleR_s, "JustAvoidAngleR");
    getStaticParam(&mJustAvoidDistFar_s, "JustAvoidDistFar");
    getStaticParam(&mJustAvoidDistNear_s, "JustAvoidDistNear");
    getStaticParam(&mIsAddRangeToFar_s, "IsAddRangeToFar");
    getStaticParam(&mIsAddRangeToNear_s, "IsAddRangeToNear");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mSeqBank_s, "SeqBank");
}

void ForkSetJustAvoid::calcJustAvoidMtx(sead::Matrix34f* mtx) {
    *mtx = mActor->getMtx();
}

// NON_MATCHING: our function's frame is smaller because the compiler keeps fewer callee-saved
// registers; the transform, the range and angle checks and every call are identical. Codegen
// only.
void ForkSetJustAvoid::calc_() {
    sead::SafeString as_name;
    if (!uking::ai::checkASAttackEventActiveAny(mActor, &as_name, *mTargetBone_s, *mSeqBank_s,
                                                true))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);

    const sead::Vector3f player_pos = accessor.getActorMtx().getTranslation();

    sead::Matrix34f just_avoid_mtx;
    calcJustAvoidMtx(&just_avoid_mtx);

    sead::Matrix34f inv;
    sead::Matrix34CalcCommon<float>::inverse(inv, just_avoid_mtx);
    const sead::Vector3f local = inv * player_pos;

    const f32 dist = sead::Mathf::sqrt(local.x * local.x + local.z * local.z);
    const f32 angle = sead::Mathf::atan2(local.x, local.z);

    f32 near_range = *mJustAvoidDistNear_s;
    if (*mIsAddRangeToNear_s)
        near_range += uking::act::getWeaponJustAvoidAcceptRange(mActor, *mWeaponIdx_s);
    if (dist <= near_range)
        return;

    f32 far_range = *mJustAvoidDistFar_s;
    if (*mIsAddRangeToFar_s)
        far_range += uking::act::getWeaponJustAvoidAcceptRange(mActor, *mWeaponIdx_s);
    if (dist > far_range)
        return;

    if (angle < -*mJustAvoidAngleR_s)
        return;
    if (angle > *mJustAvoidAngleL_s)
        return;

    if (!uking::act::PlayerBase::canStartJustAvoidSlowMotion(accessor))
        return;

    sead::FixedSafeString<9> token;
    uking::ai::getFirstCommaToken(&token, as_name);
    uking::act::PlayerBase::requestJustAvoidMaybe(accessor, true, &token, mActor);
}

}  // namespace uking::action
