#include "Game/Actor/Action/actionFreeMoveToTargetInWataer.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

FreeMoveToTargetInWataer::FreeMoveToTargetInWataer(const InitArg& arg) : FreeMoveToTarget(arg) {}

FreeMoveToTargetInWataer::~FreeMoveToTargetInWataer() = default;

bool FreeMoveToTargetInWataer::init_(sead::Heap* heap) {
    return FreeMoveToTarget::init_(heap);
}

void FreeMoveToTargetInWataer::enter_(ksys::act::ai::InlineParamPack* params) {
    FreeMoveToTarget::enter_(params);
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }
    if (*mForceUseFrontDir_s)
        cc->setRequestedVelocity(mActor->getMtx().getBase(2));
    mActor->getMtx().getBase(mFrontDir, 2);
}

bool FreeMoveToTargetInWataer::isMoveFinished() {
    const auto delta = mMoveTargetPos - mActor->getMtx().getTranslation();
    return delta.squaredLength() < sead::Mathf::square(*mFinishRadius_s);
}

void FreeMoveToTargetInWataer::updateTargetPos() {
    mMoveTargetPos = *mTargetPos_d;
}

void FreeMoveToTargetInWataer::leave_() {
    FreeMoveToTarget::leave_();
}

void FreeMoveToTargetInWataer::loadParams_() {
    FreeMoveToTarget::loadParams_();
    getStaticParam(&mAllowMoveWaterDepth_s, "AllowMoveWaterDepth");
    getStaticParam(&mForceTurnLimitSpeedStream_s, "ForceTurnLimitSpeedStream");
    getStaticParam(&mIsForceTurnAgainstStream_s, "IsForceTurnAgainstStream");
    getStaticParam(&mForceUseFrontDir_s, "ForceUseFrontDir");
}

void FreeMoveToTargetInWataer::calc_() {
    FreeMoveToTarget::calc_();
}

}  // namespace uking::action
