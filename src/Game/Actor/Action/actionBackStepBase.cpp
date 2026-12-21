#include "Game/Actor/Action/actionBackStepBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BackStepBase::BackStepBase(const InitArg& arg) : BackStepToTarget(arg) {}

BackStepBase::~BackStepBase() = default;

bool BackStepBase::init_(sead::Heap* heap) {
    return BackStepToTarget::init_(heap);
}

void BackStepBase::enter_(ksys::act::ai::InlineParamPack* params) {
    BackStepToTarget::enter_(params);
}

void BackStepBase::leave_() {
    BackStepToTarget::leave_();
}

void BackStepBase::loadParams_() {
    BackStepToTarget::loadParams_();
    getStaticParam(&mJumpDist_s, "JumpDist");
}

// Steps back towards the target position: the jump is aimed at the point #mJumpDist_s units away
// from the actor in the horizontal direction opposite to its target.
// NON_MATCHING: the actor position is written to the stack before the direction is normalized
// instead of after it and the gravity is divided just before the call instead of before the
// normalization; every value, call and result is identical.
void BackStepBase::calcJumpVelocity(f32* out_speed, sead::Vector3f* out_dir) {
    sead::Vector3f velocity;
    f32 jump_time = 0.0f;
    // The configured jump gravity is expressed per second squared, while calcJumpVelocityToPos
    // expects a gravity per frame squared; 900 is 30 frames per second, squared.
    const f32 gravity = *mJumpGravity_s / 900.0f;

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f dir = pos - *mTargetPos_d;
    dir.y = 0.0f;
    dir.normalize();
    pos += dir * *mJumpDist_s;

    uking::ai::calcJumpVelocityToPos(&velocity, mActor, &pos, &jump_time, *mJumpHeight_s, gravity);

    const f32 speed = velocity.normalize();
    *out_speed = speed;
    *out_dir = velocity;
}

void BackStepBase::calc_() {
    BackStepToTarget::calc_();
}

}  // namespace uking::action
