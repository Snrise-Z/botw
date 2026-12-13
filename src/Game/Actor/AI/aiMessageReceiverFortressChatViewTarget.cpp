#include "Game/Actor/AI/aiMessageReceiverFortressChatViewTarget.h"

namespace uking::ai {

int MessageReceiverFortressChatViewTarget::receive(const ksys::Message& message) {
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

void MessageReceiverFortressChatViewTarget::resetPayload() {}

}  // namespace uking::ai
