#include "Game/Actor/Action/actionForkAITreeVariableMove.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

ForkAITreeVariableMove::ForkAITreeVariableMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAITreeVariableMove::~ForkAITreeVariableMove() = default;

bool ForkAITreeVariableMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAITreeVariableMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkAITreeVariableMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkAITreeVariableMove::loadParams_() {
    getStaticParam(&mArrivedRadius_s, "ArrivedRadius");
    getStaticParam(&mTargetSpeed_s, "TargetSpeed");
    getStaticParam(&mRotSlerpRate_s, "RotSlerpRate");
    getStaticParam(&mKeepDistFromGround_s, "KeepDistFromGround");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsSuccessEndOnArrive_s, "IsSuccessEndOnArrive");
    getStaticParam(&mIsKeepDistFromGround_s, "IsKeepDistFromGround");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mFacePos_a, "FacePos");
}

void ForkAITreeVariableMove::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the frame rate is kept in an integer register and the rescaled X and Y components
// are stored together instead of separately.
void ForkAITreeVariableMove::updateMoveVelocity() {
    const f32 speed = *mTargetSpeed_a > 0.0f ? *mTargetSpeed_a : *mTargetSpeed_s;
    const auto frame_rate = ksys::VFR::instance()->getFrameRate();
    auto dir = *mDestinationPos_a - mActor->getMtx().getTranslation();
    const f32 distance = dir.normalize();

    if (*mIsArrivedAtDestination_a && !mDestinationChanged) {
        mMoveVelocity *= 0.95f;
        return;
    }

    mMoveVelocity += dir * ksys::VFR::instance()->getRawDeltaFrame();
    const f32 length = mMoveVelocity.length();
    if (length > 0.0f)
        mMoveVelocity *= sead::Mathf::min(speed * frame_rate, distance * 2.0f) / length;
}

}  // namespace uking::action
