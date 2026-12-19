#include "Game/Actor/AI/aiMessageReceiverHorseRideMoveToFinish.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by HorseRideMoveTo when the rider has reached its destination.
static constexpr u32 cMessageType = 0x03800023;

bool MessageReceiverHorseRideMoveToFinish::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverHorseRideMoveToFinish::resetPayload() {}

}  // namespace uking::ai
