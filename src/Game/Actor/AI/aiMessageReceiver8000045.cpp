#include "Game/Actor/AI/aiMessageReceiver8000045.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by MessageSender8000045.
static constexpr u32 cMessageType = 0x08000045;

bool MessageReceiver8000045::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiver8000045::resetPayload() {}

}  // namespace uking::ai
