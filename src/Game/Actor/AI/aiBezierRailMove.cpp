#include "Game/Actor/AI/aiBezierRailMove.h"

namespace uking::ai {

BezierRailMove::BezierRailMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BezierRailMove::~BezierRailMove() = default;

bool BezierRailMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BezierRailMove::setupRailMove() {}

// NON_MATCHING: pure codegen difference. The original computes the address of the rail mover's
// position at the call site and passes it to an empty accessor; ours calls an out-of-line
// RailMover::getPosition() that returns the position. The copied value is the same and the two
// functions have the same size.
void BezierRailMove::getRailMovePos(sead::Vector3f* out) const {
    *out = mRailMover.getPosition();
}

void BezierRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mRailMover.setRail(getRail(), 0.0f);
    mRailMover.setIsValid(true);
    startRailMove();
}

void BezierRailMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void BezierRailMove::loadParams_() {
    getStaticParam(&mIsIgnoreNoWaitStopPoint_s, "IsIgnoreNoWaitStopPoint");
}

}  // namespace uking::ai
