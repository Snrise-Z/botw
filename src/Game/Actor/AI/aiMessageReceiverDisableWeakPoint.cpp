#include "Game/Actor/AI/aiMessageReceiverDisableWeakPoint.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by uking::act::MessageSenderDisableWeakPoint.
static constexpr u32 cMessageType = 0x0800002f;

bool MessageReceiverDisableWeakPoint::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverDisableWeakPoint::resetPayload() {}

}  // namespace uking::ai
