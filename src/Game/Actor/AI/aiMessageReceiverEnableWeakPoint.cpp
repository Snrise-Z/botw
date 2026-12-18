#include "Game/Actor/AI/aiMessageReceiverEnableWeakPoint.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by uking::act::MessageSenderEnableWeakPoint.
static constexpr u32 cMessageType = 0x08000030;

bool MessageReceiverEnableWeakPoint::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverEnableWeakPoint::resetPayload() {}

}  // namespace uking::ai
