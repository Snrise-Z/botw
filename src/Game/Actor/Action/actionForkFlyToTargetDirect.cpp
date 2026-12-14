#include "Game/Actor/Action/actionForkFlyToTargetDirect.h"

#include <math/seadMathCalcCommon.h>

#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkFlyToTargetDirect::ForkFlyToTargetDirect(const InitArg& arg) : FreeMovingAction(arg) {}

// The explicit member destruction is required to keep the vtable store in the destructor; the
// compiler would otherwise elide it as the destructor body is otherwise empty.
ForkFlyToTargetDirect::~ForkFlyToTargetDirect() {
    mSpeedVFR.~VFRValue();
}

bool ForkFlyToTargetDirect::init_(sead::Heap* heap) {
    return FreeMovingAction::init_(heap);
}

void ForkFlyToTargetDirect::enter_(ksys::act::ai::InlineParamPack* params) {
    FreeMovingAction::enter_(params);

    const f32 speed = mActor->getVelocity().length();
    mSpeedVFR.value = mSpeedVFR.prev_value = speed;
    mFlags.set(Flag::Changeable);
}

void ForkFlyToTargetDirect::leave_() {
    FreeMovingAction::leave_();

    if (*mOnEndForceStop_s)
        mActor->setVelocity(sead::Vector3f::zero);
}

void ForkFlyToTargetDirect::loadParams_() {
    FreeMovingAction::loadParams_();
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mMoveSpd_s, "MoveSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mOnEndForceStop_s, "OnEndForceStop");
    getStaticParam(&mOnGround_s, "OnGround");
}

// NON_MATCHING: identical logic; only the register allocation of the position/direction
// temporaries and the instruction scheduling differ.
void ForkFlyToTargetDirect::calc_() {
    FreeMovingAction::calc_();

    const f32 max_speed = sead::Mathf::max(*mMoveSpd_s, mSpeedVFR.value);
    mSpeedVFR.lerp(*mMoveSpd_s, 0.12f, max_speed * 0.2f, max_speed * 0.05f);
    mSpeedVFR.updateStats();

    const sead::Matrix34f& mtx = mActor->getMtx();
    const f32 pos_x = mtx.m[0][3];
    const f32 pos_y = mtx.m[1][3];
    const f32 pos_z = mtx.m[2][3];

    sead::Vector3f target = *mTargetPos_d;
    if (*mOnGround_s) {
        sead::Vector3f start = target;
        start.y = pos_y + 1.0f;
        if (!uking::act::raycastBgAlongDirMaybe(10.0f, &target, start, -sead::Vector3f::ey))
            target = *mTargetPos_d;
    }

    sead::Vector3f dir{target.x - pos_x, target.y - pos_y, target.z - pos_z};
    const f32 dist = dir.length();
    if (dist > 0.0f)
        dir *= 1.0f / dist;

    sead::Vector3f new_pos;
    if (dist < mSpeedVFR.value) {
        new_pos = target;
    } else {
        new_pos.x = pos_x + dir.x * mSpeedVFR.value;
        new_pos.y = pos_y + dir.y * mSpeedVFR.value;
        new_pos.z = pos_z + dir.z * mSpeedVFR.value;
    }

    mActor->setPosition(new_pos);

    if (dist - mSpeedVFR.value < *mFinRadius_s)
        setFinished();
}

}  // namespace uking::action
