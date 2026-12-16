#include "Game/Actor/AI/aiSeqAtHitAction.h"

#include "Game/Actor/System/actActorAtk.h"

namespace uking::ai {

SeqAtHitAction::SeqAtHitAction(const InitArg& arg) : SeqTwoAction(arg) {}

SeqAtHitAction::~SeqAtHitAction() = default;

bool SeqAtHitAction::init_(sead::Heap* heap) {
    return SeqTwoAction::init_(heap);
}

void SeqAtHitAction::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTwoAction::enter_(params);
    mIsHit = false;
}

void SeqAtHitAction::calc_() {
    if (uking::act::hasAttackInfo(mActor))
        mIsHit = true;
    SeqTwoAction::calc_();
}

void SeqAtHitAction::leave_() {
    SeqTwoAction::leave_();
}

void SeqAtHitAction::loadParams_() {
    SeqTwoAction::loadParams_();
}

bool SeqAtHitAction::shouldChangeToSecondAction() const {
    if (!mIsHit)
        return false;
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
