#include "Game/Actor/Action/actionForkGanonAscendingCreateManage.h"

namespace uking::action {

// The receiver's destructor is trivial, but it is defined in this file so that the destructor of
// the action that owns the receiver can inline it, like the original does.
MessageReceiverCreateAtMtx::~MessageReceiverCreateAtMtx() = default;

// NON_MATCHING: the two zero stores for the receiver's remaining time and the trailing counter are
// merged into a single wider store; the same fields are set to the same values.
ForkGanonAscendingCreateManage::ForkGanonAscendingCreateManage(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

// NON_MATCHING: the original inlines the destruction of the message receiver member into the
// destructor, while ours calls the receiver's out-of-line destructor; the receiver is destroyed
// the same way.
ForkGanonAscendingCreateManage::~ForkGanonAscendingCreateManage() = default;

bool ForkGanonAscendingCreateManage::init_(sead::Heap* heap) {
    uking::act::createActorPool(&mActorPool, heap, mCreateGrudgeName_s.cstr(), *mMaxNum_s);
    return true;
}

void ForkGanonAscendingCreateManage::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkGanonAscendingCreateManage::leave_() {
    uking::act::ActorPoolEntry* entry = mActorPool.mEntries;
    for (u32 i = 0; i != mActorPool.mCount; ++i, ++entry)
        uking::act::resetActorPoolEntry(entry);
}

// NON_MATCHING: the original tests only the lowest bit of the receiver's result and keeps an
// explicit zero store for the not-handled path, while ours tests the whole result; the same calls
// are made in the same order and the same value is returned.
bool ForkGanonAscendingCreateManage::handleMessage_(const ksys::Message& message) {
    if (!(mReceiver.receive(message) & 1))
        return false;

    uking::act::placeActorPoolEntryAtMtx(&mActorPool, mReceiver.mMatrix, mReceiver.mRestDistTime);
    mReceiver.reset();
    return true;
}

bool ForkGanonAscendingCreateManage::hasUpdateForPreDeleteCb() {
    return true;
}

bool ForkGanonAscendingCreateManage::updateForPreDelete() {
    uking::act::deleteActorPool(&mActorPool);
    return true;
}

void ForkGanonAscendingCreateManage::loadParams_() {
    getStaticParam(&mMaxNum_s, "MaxNum");
    getStaticParam(&mCreateGrudgeName_s, "CreateGrudgeName");
}

void ForkGanonAscendingCreateManage::calc_() {
    uking::act::updateSleepingActorPlacementEntriesMaybe(&mActorPool);
}

}  // namespace uking::action
