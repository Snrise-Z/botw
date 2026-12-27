#include "Game/Actor/actLegIkPair.h"

namespace uking::act {

bool LegIkPairBase::initialize(sead::Heap* heap, const InitArg* arg, ksys::act::Actor* owner) {
    mOwner = owner;
    if (!mOwner || !init(heap, arg))
        return false;

    // Both accessors are called after successful initialization, even if their results are unused.
    getFirstFootIk();
    getSecondFootIk();
    return true;
}

void LegIkPairBase::reset() {
    if (auto* first = getFirstFootIk())
        first->resetState();
    if (auto* second = getSecondFootIk())
        second->resetState();
}

void LegIkPairBase::calc(const sead::Matrix34f&, bool, f32, ksys::phys::SystemGroupHandler*) {
    if (auto* first = getFirstFootIk())
        first->update();
    if (auto* second = getSecondFootIk())
        second->update();
}

LegIkPair::~LegIkPair() {
    for (auto& foot : mFeet)
        foot.finalize();
}

LegIkBase* LegIkPair::getFirstFootIk() {
    return &mFeet[0];
}

LegIkBase* LegIkPair::getSecondFootIk() {
    return &mFeet[1];
}

}  // namespace uking::act
