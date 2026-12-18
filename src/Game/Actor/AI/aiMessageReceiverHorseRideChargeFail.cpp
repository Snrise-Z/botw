#include "Game/Actor/AI/aiMessageReceiverHorseRideChargeFail.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by HorseRiddenByEnemyAI when the horse ride charge attack failed.
static constexpr u32 cMessageType = 0x03800022;

bool MessageReceiverHorseRideChargeFail::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverHorseRideChargeFail::resetPayload() {}

}  // namespace uking::ai
