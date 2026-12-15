#include "Game/Actor/AI/aiMessageReceiverBossAwake.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverBossAwake::~MessageReceiverBossAwake() = default;

int MessageReceiverBossAwake::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverBossAwake::resetPayload() {}

}  // namespace uking::ai
