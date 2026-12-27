#include "Game/Actor/AI/behaviorSealNoPlayerNotice.h"

namespace uking::behavior {

SealNoPlayerNotice::SealNoPlayerNotice(const InitArg& arg) : Behavior(arg) {}

SealNoPlayerNotice::~SealNoPlayerNotice() = default;

bool SealNoPlayerNotice::init_(sead::Heap* heap) {
    return true;
}

void SealNoPlayerNotice::enter() {
    ++*mSealNoPlayerAwnRequestCount;
}

void SealNoPlayerNotice::calc() {}

void SealNoPlayerNotice::leave() {
    --*mSealNoPlayerAwnRequestCount;
}

void SealNoPlayerNotice::loadParams() {
    getAITreeVariable(&mSealNoPlayerAwnRequestCount, "SealNoPlayerAwnRequestCount");
}

}  // namespace uking::behavior
