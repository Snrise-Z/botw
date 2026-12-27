#include "Game/Actor/AI/behaviorSetDamageCallback.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::behavior {

SetDamageCallback::SetDamageCallback(const InitArg& arg) : Behavior(arg) {}

SetDamageCallback::~SetDamageCallback() = default;

bool SetDamageCallback::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void SetDamageCallback::enter() {
    ai::addDamageCallback(mActor, *mTiming, getDamageCallback());
}

void SetDamageCallback::calc() {
    Behavior::calc();
}

void SetDamageCallback::leave() {
    ai::removeDamageCallbackTiming(mActor, getDamageCallback());
}

void SetDamageCallback::loadParams() {
    getS32(&mTiming, "Timing");
}

}  // namespace uking::behavior
