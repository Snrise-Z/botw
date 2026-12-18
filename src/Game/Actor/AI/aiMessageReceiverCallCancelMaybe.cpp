#include "Game/Actor/AI/aiMessageReceiverCallCancelMaybe.h"

#include "Game/Actor/System/actLockedProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Call-cancel message type sent by MessageSenderCallCancelMaybe.
static constexpr u32 cMessageType = 0x08000008;

// NON_MATCHING: the destination address for the link copy is materialised after the spin
// lock's acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverCallCancelMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<uking::act::LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mSenderLink = payload->mLink;
    payload->mLock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
