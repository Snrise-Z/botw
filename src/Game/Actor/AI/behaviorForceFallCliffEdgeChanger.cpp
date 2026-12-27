#include "Game/Actor/AI/behaviorForceFallCliffEdgeChanger.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::behavior {

namespace {

constexpr int cForceFallCliffEdgeBit = 14;

}  // namespace

ForceFallCliffEdgeChanger::ForceFallCliffEdgeChanger(const InitArg& arg) : Behavior(arg) {}

ForceFallCliffEdgeChanger::~ForceFallCliffEdgeChanger() = default;

bool ForceFallCliffEdgeChanger::init_(sead::Heap* heap) {
    return true;
}

// NON_MATCHING: changeBit computes the cleared flags before the set flags, reversing the
// register assignments for the two alternatives selected by State.
void ForceFallCliffEdgeChanger::enter() {
    if (auto* cc = mActor->getCharacterController()) {
        mPreviousState = cc->mFlags2.isOnBit(cForceFallCliffEdgeBit);
        cc->mFlags2.changeBit(cForceFallCliffEdgeBit, *mState);
    }
}

void ForceFallCliffEdgeChanger::calc() {}

// NON_MATCHING: The cleared and set flag values are computed in the opposite order before
// selecting the one corresponding to the saved bit.
void ForceFallCliffEdgeChanger::leave() {
    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.changeBit(cForceFallCliffEdgeBit, mPreviousState);
}

void ForceFallCliffEdgeChanger::loadParams() {
    getBool(&mState, "State");
}

}  // namespace uking::behavior
