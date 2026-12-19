#include "Game/Actor/Action/actionWaterUpDownMove.h"

#include "KingSystem/ActorSystem/AS/ASEvent.h"

namespace uking::action {

WaterUpDownMove::WaterUpDownMove(const InitArg& arg) : WaterDepthMoveBase(arg) {}

WaterUpDownMove::~WaterUpDownMove() = default;

bool WaterUpDownMove::init_(sead::Heap* heap) {
    return WaterDepthMoveBase::init_(heap);
}

void WaterUpDownMove::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterDepthMoveBase::enter_(params);
    mTargetDepth = *mStartDepth_s;
}

void WaterUpDownMove::leave_() {
    WaterDepthMoveBase::leave_();
}

void WaterUpDownMove::loadParams_() {
    WaterDepthMoveBase::loadParams_();
    getStaticParam(&mStartDepth_s, "StartDepth");
    getStaticParam(&mTargetDepth_s, "TargetDepth");
}

void WaterUpDownMove::startUpDownMove(ksys::as::ASEvent* event) {
    calcUpDownMoveProfile(*mTargetDepth_s, event->mValue);
}

void WaterUpDownMove::calc_() {
    WaterDepthMoveBase::calc_();
}

}  // namespace uking::action
