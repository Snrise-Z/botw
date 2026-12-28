#include "Game/Actor/AI/behaviorSetAcceptOnlyBombDCCallback.h"

namespace uking::behavior {

// NON_MATCHING: The compiler clears the callback options before the two parameter pointers
// and schedules both table address loads together after clearing the event ID.
SetAcceptOnlyBombDCCallback::SetAcceptOnlyBombDCCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetAcceptOnlyBombDCCallback::~SetAcceptOnlyBombDCCallback() = default;

bool SetAcceptOnlyBombDCCallback::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetAcceptOnlyBombDCCallback::enter() {
    SetDamageCallback::enter();
    mDamageCallback.mIsThroughEffectiveDamage = *mIsThroughEffectiveDamage;
    mDamageCallback.mIsThroughDieAttribute = *mIsThroughDieAttribute;
}

void SetAcceptOnlyBombDCCallback::calc() {
    SetDamageCallback::calc();
}

void SetAcceptOnlyBombDCCallback::leave() {
    SetDamageCallback::leave();
}

void SetAcceptOnlyBombDCCallback::loadParams() {
    SetDamageCallback::loadParams();
    getBool(&mIsThroughEffectiveDamage, "IsThroughEffectiveDamage");
    getBool(&mIsThroughDieAttribute, "IsThroughDieAttribute");
}

ksys::act::DamageCallback* SetAcceptOnlyBombDCCallback::getDamageCallback() {
    return &mDamageCallback;
}

}  // namespace uking::behavior
