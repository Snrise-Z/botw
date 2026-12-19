#include "Game/Actor/AI/aiRailMoveRandomIgnoreStop.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiBezierRailMove.h"

namespace uking::ai {

RailMoveRandomIgnoreStop::RailMoveRandomIgnoreStop(const InitArg& arg) : RailMoveWithClose(arg) {}

RailMoveRandomIgnoreStop::~RailMoveRandomIgnoreStop() = default;

bool RailMoveRandomIgnoreStop::init_(sead::Heap* heap) {
    return RailMoveWithClose::init_(heap);
}

void RailMoveRandomIgnoreStop::enter_(ksys::act::ai::InlineParamPack* params) {
    RailMoveWithClose::enter_(params);
}

void RailMoveRandomIgnoreStop::calc_() {
    RailMoveWithClose::calc_();
}

void RailMoveRandomIgnoreStop::leave_() {
    RailMoveWithClose::leave_();
}

void RailMoveRandomIgnoreStop::loadParams_() {
    RailMoveWithClose::loadParams_();
    getStaticParam(&mStopRate_s, "StopRate");
}

// Stops at the rail point with a probability of StopRate percent and keeps moving along the rail
// otherwise.
void RailMoveRandomIgnoreStop::onReachRailPoint() {
    const s32 value = sead::GlobalRandom::instance()->getU32(100);
    if (value < *mStopRate_s)
        BezierRailMove::onReachRailPoint();
    else
        changeToNextRailMove();
}

}  // namespace uking::ai
