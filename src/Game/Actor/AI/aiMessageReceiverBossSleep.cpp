#include "Game/Actor/AI/aiMessageReceiverBossSleep.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverBossSleep::~MessageReceiverBossSleep() = default;

int MessageReceiverBossSleep::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverBossSleep::resetPayload() {}

}  // namespace uking::ai
