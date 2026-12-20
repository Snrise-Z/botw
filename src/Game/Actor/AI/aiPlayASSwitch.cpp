#include "Game/Actor/AI/aiPlayASSwitch.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

PlayASSwitch::PlayASSwitch(const InitArg& arg) : SimpleLiftable(arg) {}

// NON_MATCHING: the original inlines MessageReceiverLifted's destructor here (through
// SimpleLiftable's inline destructor); that destructor is defined out of line, so this one
// calls it instead. Codegen only.
PlayASSwitch::~PlayASSwitch() = default;

bool PlayASSwitch::init_(sead::Heap* heap) {
    return SimpleLiftable::init_(heap);
}

void PlayASSwitch::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleLiftable::enter_(params);
    mIsOnAS = false;
    changeAS(mOffAS_s.cstr(), *mIsIgnoreSameOffAS_s, 0, 0);
}

void PlayASSwitch::calc_() {
    SimpleLiftable::calc_();
    if (mIsOnAS) {
        changeAS(mOnAS_s.cstr(), *mIsIgnoreSameOnAS_s, 0, 0);
        mIsOnAS = false;
    } else {
        changeAS(mOffAS_s.cstr(), *mIsIgnoreSameOffAS_s, 0, 0);
    }
}

void PlayASSwitch::leave_() {
    SimpleLiftable::leave_();
}

// Message 0x03000009: tells the observed actor that it was heard.
bool PlayASSwitch::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == 0x03000009)
        mIsOnAS = true;

    return SimpleLiftable::handleMessage_(message);
}

void PlayASSwitch::loadParams_() {
    getStaticParam(&mIsIgnoreSameOnAS_s, "IsIgnoreSameOnAS");
    getStaticParam(&mIsIgnoreSameOffAS_s, "IsIgnoreSameOffAS");
    getStaticParam(&mOnAS_s, "OnAS");
    getStaticParam(&mOffAS_s, "OffAS");
}

}  // namespace uking::ai
