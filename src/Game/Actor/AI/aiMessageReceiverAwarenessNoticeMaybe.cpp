#include "Game/Actor/AI/aiMessageReceiverAwarenessNoticeMaybe.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Awareness notice message type.
static constexpr u32 cMessageType = 0x080000b3;

MessageReceiverAwarenessNoticeMaybe::~MessageReceiverAwarenessNoticeMaybe() = default;

// NON_MATCHING: the destination address for the link copy is materialised after the spin
// lock's acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverAwarenessNoticeMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mNoticeLink = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverAwarenessNoticeMaybe::resetPayload() {}

}  // namespace uking::ai
