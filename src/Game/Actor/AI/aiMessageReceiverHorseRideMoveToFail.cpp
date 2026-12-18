#include "Game/Actor/AI/aiMessageReceiverHorseRideMoveToFail.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by HorseRideMoveTo when the rider can no longer reach its destination.
static constexpr u32 cMessageType = 0x03800024;

bool MessageReceiverHorseRideMoveToFail::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverHorseRideMoveToFail::resetPayload() {}

}  // namespace uking::ai
