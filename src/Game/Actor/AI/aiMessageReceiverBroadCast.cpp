#include "Game/Actor/AI/aiMessageReceiverBroadCast.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Broadcast registration message type sent by MessageSenderBroadCast.
static constexpr u32 cMessageType = 0x08000040;

// NON_MATCHING: the destination address for the link copy is materialised after the spin
// lock's acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverBroadCast::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mPayload.link = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverBroadCast::resetPayload() {}

}  // namespace uking::ai
