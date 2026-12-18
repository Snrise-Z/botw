#include "Game/Actor/AI/aiMessageReceiverTeachPlayerInArea.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Teach player in area message type.
static constexpr u32 cMessageType = 0x080000b8;

MessageReceiverTeachPlayerInArea::~MessageReceiverTeachPlayerInArea() = default;

// NON_MATCHING: the destination address for the link copy is materialised after the spin lock's
// acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverTeachPlayerInArea::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mPlayerLink = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverTeachPlayerInArea::resetPayload() {}

}  // namespace uking::ai
