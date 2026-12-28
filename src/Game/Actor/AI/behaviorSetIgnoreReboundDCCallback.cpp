#include "Game/Actor/AI/behaviorSetIgnoreReboundDCCallback.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::behavior {

// NON_MATCHING: The compiler clears the callback links before the first two parameter pointers
// and clears the rebound flags before storing the callback's table pointer.
SetIgnoreReboundDCCallback::SetIgnoreReboundDCCallback(const InitArg& arg) : Behavior(arg) {}

SetIgnoreReboundDCCallback::~SetIgnoreReboundDCCallback() = default;

bool SetIgnoreReboundDCCallback::init_(sead::Heap* heap) {
    return true;
}

void SetIgnoreReboundDCCallback::enter() {
    ai::addDamageCallback(mActor, 1, &mDamageCallback);
    auto& enabled = mDamageCallback.mEnabledRebounds;
    enabled.changeBit(0, *mEnableRebound);
    enabled.changeBit(1, *mEnableReboundStrong);
    enabled.changeBit(2, *mEnableReboundSuper);
}

void SetIgnoreReboundDCCallback::calc() {}

void SetIgnoreReboundDCCallback::leave() {
    ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
}

void SetIgnoreReboundDCCallback::loadParams() {
    getBool(&mEnableRebound, "EnableRebound");
    getBool(&mEnableReboundStrong, "EnableReboundStrong");
    getBool(&mEnableReboundSuper, "EnableReboundSuper");
}

}  // namespace uking::behavior
