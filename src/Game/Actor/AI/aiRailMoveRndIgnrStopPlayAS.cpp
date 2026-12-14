#include "Game/Actor/AI/aiRailMoveRndIgnrStopPlayAS.h"

#include "Game/Actor/AI/aiBezierRailMove.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

RailMoveRndIgnrStopPlayAS::RailMoveRndIgnrStopPlayAS(const InitArg& arg)
    : RailMoveRandomIgnoreStop(arg) {}

RailMoveRndIgnrStopPlayAS::~RailMoveRndIgnrStopPlayAS() = default;

bool RailMoveRndIgnrStopPlayAS::init_(sead::Heap* heap) {
    return RailMoveRandomIgnoreStop::init_(heap);
}

void RailMoveRndIgnrStopPlayAS::enter_(ksys::act::ai::InlineParamPack* params) {
    RailMoveRandomIgnoreStop::enter_(params);
}

void RailMoveRndIgnrStopPlayAS::calc_() {
    RailMoveRandomIgnoreStop::calc_();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ＡＳ再生"))
            changeToNextRailMove();
    }
}

void RailMoveRndIgnrStopPlayAS::leave_() {
    RailMoveRandomIgnoreStop::leave_();
}

void RailMoveRndIgnrStopPlayAS::loadParams_() {
    RailMoveRandomIgnoreStop::loadParams_();
}

void RailMoveRndIgnrStopPlayAS::onReachRailPoint() {
    const char* as_key =
        mRailMover.getRail()->getPointWaitASKeyName(static_cast<s32>(mRailMover.getProgress()));
    if (!as_key || sead::SafeString(as_key).isEmpty()) {
        RailMoveRandomIgnoreStop::onReachRailPoint();
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addPointer(const_cast<char*>(as_key), "DynASKey", ksys::AIDefParamType::String, -1);
    changeChild("ＡＳ再生", &pack);
}

}  // namespace uking::ai
