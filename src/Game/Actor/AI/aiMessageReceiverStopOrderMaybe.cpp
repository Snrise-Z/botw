#include "Game/Actor/AI/aiMessageReceiverStopOrderMaybe.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Stop order message type.
static constexpr u32 cMessageType = 0x08000046;

MessageReceiverStopOrderMaybe::~MessageReceiverStopOrderMaybe() = default;

bool MessageReceiverStopOrderMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverStopOrderMaybe::resetPayload() {}

}  // namespace uking::ai
