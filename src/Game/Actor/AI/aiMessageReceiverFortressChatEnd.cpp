#include "Game/Actor/AI/aiMessageReceiverFortressChatEnd.h"

namespace uking::ai {

int MessageReceiverFortressChatEnd::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mTargetLink;
    payload->lock.lock();
    link = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverFortressChatEnd::resetPayload() {}

}  // namespace uking::ai
