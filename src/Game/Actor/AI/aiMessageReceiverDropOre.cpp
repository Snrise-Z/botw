#include "Game/Actor/AI/aiMessageReceiverDropOre.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by MessageSenderDropOre.
static constexpr u32 cMessageType = 0x080000aa;

bool MessageReceiverDropOre::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverDropOre::resetPayload() {}

}  // namespace uking::ai
