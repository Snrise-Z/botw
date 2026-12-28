#include "Game/Actor/AI/behaviorSetPopPoolDamageAttrDCCallback.h"

namespace uking::behavior {

// NON_MATCHING: The event ID is cleared before loading the behavior table address, and the
// next and manager pointers are cleared before the two parameter pointers instead of after them.
SetPopPoolDamageAttrDCCallback::SetPopPoolDamageAttrDCCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetPopPoolDamageAttrDCCallback::~SetPopPoolDamageAttrDCCallback() = default;

bool SetPopPoolDamageAttrDCCallback::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

static s32 getDamageType(s32 attr) {
    switch (attr) {
    case -1:
        return -1;
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 5;
    case 3:
        return 17;
    case 4:
        return 21;
    case 5:
        return 22;
    default:
        return -1;
    }
}

void SetPopPoolDamageAttrDCCallback::enter() {
    mDamageCallback.mAttrForSmall = getDamageType(*mAttrForSmall);
    mDamageCallback.mAttrForFinish = getDamageType(*mAttrForFinish);
    SetDamageCallback::enter();
}

void SetPopPoolDamageAttrDCCallback::calc() {
    SetDamageCallback::calc();
}

void SetPopPoolDamageAttrDCCallback::leave() {
    SetDamageCallback::leave();
}

void SetPopPoolDamageAttrDCCallback::loadParams() {
    SetDamageCallback::loadParams();
    getS32(&mAttrForSmall, "AttrForSmall");
    getS32(&mAttrForFinish, "AttrForFinish");
}

ksys::act::DamageCallback* SetPopPoolDamageAttrDCCallback::getDamageCallback() {
    return &mDamageCallback;
}

}  // namespace uking::behavior
