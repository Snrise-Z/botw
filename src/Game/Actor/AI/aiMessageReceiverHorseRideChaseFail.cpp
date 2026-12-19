#include "Game/Actor/AI/aiMessageReceiverHorseRideChaseFail.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by HorseRiddenByEnemyAI when the horse ride chase failed.
static constexpr u32 cMessageType = 0x03800021;

bool MessageReceiverHorseRideChaseFail::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverHorseRideChaseFail::resetPayload() {}

}  // namespace uking::ai
