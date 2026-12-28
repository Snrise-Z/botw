#include "Game/Actor/AI/behaviorSetFixedNoActionDCCallBack.h"

namespace uking::behavior {

SetFixedNoActionDCCallBack::SetFixedNoActionDCCallBack(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetFixedNoActionDCCallBack::~SetFixedNoActionDCCallBack() = default;

bool SetFixedNoActionDCCallBack::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetFixedNoActionDCCallBack::enter() {
    SetDamageCallback::enter();
}

void SetFixedNoActionDCCallBack::calc() {
    SetDamageCallback::calc();
}

void SetFixedNoActionDCCallBack::leave() {
    SetDamageCallback::leave();
}

void SetFixedNoActionDCCallBack::loadParams() {
    SetDamageCallback::loadParams();
}

ksys::act::DamageCallback* SetFixedNoActionDCCallBack::getDamageCallback() {
    return &mDamageCallback;
}

}  // namespace uking::behavior
