#include "Game/Actor/AI/aiMessageReceiverAlarmLynel.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Alarm message type sent by MessageSenderAlarmLynel.
static constexpr u32 cMessageType = 0x080000ac;

MessageReceiverAlarmLynel::~MessageReceiverAlarmLynel() = default;

int MessageReceiverAlarmLynel::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mValue = payload->value;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverAlarmLynel::resetPayload() {}

}  // namespace uking::ai
