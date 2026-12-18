#include "Game/Actor/AI/aiMessageReceiverHorseRideTurnFinish.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by HorseRideTurn when the rider has finished turning.
static constexpr u32 cMessageType = 0x03800025;

bool MessageReceiverHorseRideTurnFinish::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverHorseRideTurnFinish::resetPayload() {}

}  // namespace uking::ai
