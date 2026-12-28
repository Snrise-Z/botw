#include "Game/Actor/AI/behaviorSetIgnoreSmallHitDCCallBack.h"

namespace uking::behavior {

SetIgnoreSmallHitDCCallBack::SetIgnoreSmallHitDCCallBack(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetIgnoreSmallHitDCCallBack::~SetIgnoreSmallHitDCCallBack() = default;

bool SetIgnoreSmallHitDCCallBack::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetIgnoreSmallHitDCCallBack::enter() {
    SetDamageCallback::enter();
}

void SetIgnoreSmallHitDCCallBack::calc() {
    SetDamageCallback::calc();
}

void SetIgnoreSmallHitDCCallBack::leave() {
    SetDamageCallback::leave();
}

void SetIgnoreSmallHitDCCallBack::loadParams() {
    SetDamageCallback::loadParams();
}

ksys::act::DamageCallback* SetIgnoreSmallHitDCCallBack::getDamageCallback() {
    return &mDamageCallback;
}

}  // namespace uking::behavior
