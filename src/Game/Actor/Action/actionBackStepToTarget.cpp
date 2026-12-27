#include "Game/Actor/Action/actionBackStepToTarget.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

BackStepToTarget::BackStepToTarget(const InitArg& arg) : ActionEx(arg) {}

void BackStepToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

void BackStepToTarget::leave_() {
    ActionEx::leave_();
}

void BackStepToTarget::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mJumpGravity_s, "JumpGravity");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mCheckRotEvent_s, "CheckRotEvent");
}

void BackStepToTarget::calc_() {
    ActionEx::calc_();
}

// NON_MATCHING: the position is copied before the gravity calculation and the scaled velocity
// components are stored in different pairs.
bool BackStepToTarget::isNearGroundWhileFalling() {
    const f32 gravity = *mJumpGravity_s;
    auto* cc = mActor->getCharacterController();
    sead::Vector3f velocity{0.0f, 0.0f, 0.0f};
    if (!cc)
        return false;
    cc->getVelocity(&velocity);
    velocity *= 1.0f / 30.0f;
    if (!(velocity.y < 0.0f))
        return false;

    sead::Vector3f predicted;
    mActor->getMtx().getTranslation(predicted);
    const auto pos = predicted;
    predicted.y += gravity / 900.0f * 0.5f + velocity.y;
    return act::rayCastSimple(predicted, pos, nullptr, nullptr, nullptr, 0.0f);
}

void BackStepToTarget::updateMoveVelocity() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setSpeed(mMoveSpeed * 30.0f);
        act::setCharacterControllerFrontDir(cc, mMoveDir);
    }
}

void BackStepToTarget::getDirToTarget(sead::Vector3f* out, const sead::Vector3f& up) {
    auto dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();
    *out = dir;
}

void BackStepToTarget::applyStopSpeedRatio() {
    act::dampLinearVelocity(mActor, *mStopSpeedRatio_s);
}

void BackStepToTarget::applyStopRotSpeedRatio() {
    if (auto* cc = mActor->getCharacterController())
        act::dampCharacterControllerAngularVelocity(cc, *mStopRotSpeedRatio_s);
}

f32 BackStepToTarget::getJumpHeight() {
    return *mJumpHeight_s;
}

}  // namespace uking::action
