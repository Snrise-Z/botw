#include "Game/Actor/AI/aiMessageReceiverCautionAtPos.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverCautionAtPos::~MessageReceiverCautionAtPos() = default;

bool MessageReceiverCautionAtPos::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mPos = payload->pos;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverCautionAtPos::resetPayload() {}

}  // namespace uking::ai
