#include "Game/Actor/Action/actionFreeMoveToTarget.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

FreeMoveToTarget::FreeMoveToTarget(const InitArg& arg) : FreeMove(arg) {}

FreeMoveToTarget::~FreeMoveToTarget() = default;

bool FreeMoveToTarget::init_(sead::Heap* heap) {
    return FreeMove::init_(heap);
}

void FreeMoveToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    FreeMove::enter_(params);
    mTimer.reset(static_cast<f32>(*mTargetUpdateInterval_s) + 0.5f);
}

void FreeMoveToTarget::leave_() {
    FreeMove::leave_();
}

void FreeMoveToTarget::loadParams_() {
    FreeMove::loadParams_();
    getStaticParam(&mTargetUpdateInterval_s, "TargetUpdateInterval");
    getStaticParam(&mFinishRadius_s, "FinishRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool FreeMoveToTarget::initMove(ksys::phys::CharacterController* cc) {
    if (!cc)
        return false;

    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    mDirection = *mTargetPos_d - actor_pos;
    const f32 distance = mDirection.normalize();
    if (distance <= *mFinishRadius_s)
        mDirection = cc->mVelocity;

    setMoveSpeedMaybe(cc->getSpeed());
    return true;
}

bool FreeMoveToTarget::isMoveFinished() {
    const sead::Vector3f delta = getActor()->getMtx().getTranslation() - *mTargetPos_d;
    return delta.squaredLength() <= sead::Mathf::square(*mFinishRadius_s);
}

void FreeMoveToTarget::calc_() {
    mTimer.update();
    if (mTimer.hasEnded(0.0f)) {
        if (auto* cc = getActor()->getCharacterController())
            initMove(cc);
        mTimer.reset(static_cast<f32>(*mTargetUpdateInterval_s) + 0.5f);
    }

    FreeMove::calc_();
}

}  // namespace uking::action
