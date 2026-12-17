#include "Game/Actor/AI/aiWaitNearTarget.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WaitNearTarget::WaitNearTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WaitNearTarget::~WaitNearTarget() = default;

bool WaitNearTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WaitNearTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    const f32 dx = actor_pos.x - mTargetPos_d->x;
    const f32 dz = actor_pos.z - mTargetPos_d->z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    // Change to the approach child when the target is already within the close distance.
    if (*mBaseDist_s + *mStartCloseDistOffset_s +
            uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s) <=
        dist) {
        if (!*mIsCheckLineReachableForClose_s ||
            uking::act::checkNavMeshLineOfSightToTarget(
                getActor(), mTargetPos_d, nullptr, -1,
                *mBaseDist_s + *mStartCloseDistOffset_s +
                    uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s))) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("近づき", &pack);
            return;
        }
    }

    changeToStandbyChild();
}

void WaitNearTarget::changeToStandbyChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("待機", &pack);
}

void WaitNearTarget::calc_() {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    const f32 dx = actor_pos.x - mTargetPos_d->x;
    const f32 dz = actor_pos.z - mTargetPos_d->z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    auto* child = getCurrentChild();
    child->setDynamicParam(*mTargetPos_d, "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        // The child is done; keep waiting as long as the target has not moved out of range.
        const f32 out_dist = *mBaseDist_s + *mOutDistOffset_s +
                             uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s);
        if (out_dist <= dist)
            setFailed();
        else
            changeToStandbyChild();
        return;
    }

    if (!child->isChangeable())
        return;

    const f32 out_dist = *mBaseDist_s + *mOutDistOffset_s +
                         uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s);
    if (out_dist <= dist) {
        setFailed();
        return;
    }

    if (!isCurrentChild("待機"))
        return;

    if (*mBaseDist_s + *mStartCloseDistOffset_s +
            uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s) <=
        dist) {
        if (!*mIsCheckLineReachableForClose_s ||
            uking::act::checkNavMeshLineOfSightToTarget(
                getActor(), mTargetPos_d, nullptr, -1,
                *mBaseDist_s + *mStartCloseDistOffset_s +
                    uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s))) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("近づき", &pack);
        }
    }
}

void WaitNearTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WaitNearTarget::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mStartCloseDistOffset_s, "StartCloseDistOffset");
    getStaticParam(&mOutDistOffset_s, "OutDistOffset");
    getStaticParam(&mIsCheckLineReachableForClose_s, "IsCheckLineReachableForClose");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
