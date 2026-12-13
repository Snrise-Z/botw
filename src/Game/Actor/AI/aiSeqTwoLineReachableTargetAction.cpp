#include "Game/Actor/AI/aiSeqTwoLineReachableTargetAction.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

SeqTwoLineReachableTargetAction::SeqTwoLineReachableTargetAction(const InitArg& arg)
    : SeqTwoLineReachableTarget(arg) {}

SeqTwoLineReachableTargetAction::~SeqTwoLineReachableTargetAction() = default;

bool SeqTwoLineReachableTargetAction::init_(sead::Heap* heap) {
    return SeqTwoLineReachableTarget::init_(heap);
}

void SeqTwoLineReachableTargetAction::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTwoLineReachableTarget::enter_(params);
}

void SeqTwoLineReachableTargetAction::calc_() {
    SeqTwoLineReachableTarget::calc_();
}

void SeqTwoLineReachableTargetAction::leave_() {
    SeqTwoLineReachableTarget::leave_();
}

void SeqTwoLineReachableTargetAction::loadParams_() {
    SeqTwoLineReachableTarget::loadParams_();
}

sead::Vector3f* SeqTwoLineReachableTargetAction::getTargetPos() {
    const sead::Vector3f* pos = getEnemyTargetPos(mActor);
    // Keep this a regular call: the original does not turn the return into a sibling call.
    asm volatile("" ::: "memory");
    return const_cast<sead::Vector3f*>(pos);
}

}  // namespace uking::ai
