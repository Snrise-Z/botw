#include "Game/Actor/AI/aiMessageReceiverHorseRideTurnFail.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by HorseRideTurn when the rider can no longer turn.
static constexpr u32 cMessageType = 0x03800026;

bool MessageReceiverHorseRideTurnFail::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverHorseRideTurnFail::resetPayload() {}

}  // namespace uking::ai
