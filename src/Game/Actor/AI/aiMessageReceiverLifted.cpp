#include "Game/Actor/AI/aiMessageReceiverLifted.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Lifted message type.
static constexpr u32 cMessageType = 0x05800000;

MessageReceiverLifted::~MessageReceiverLifted() = default;

// NON_MATCHING: the destination address for the link copy is materialised after the spin lock's
// acquire loop instead of before it (pure instruction scheduling difference).
int MessageReceiverLifted::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mTargetLink = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverLifted::resetPayload() {}

}  // namespace uking::ai
