#include "Game/Actor/Action/actionMessageReceiverBroadCastUnregister.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// TODO: give this message type a proper name once its sender is decompiled.
static constexpr u32 cUnregisterMessageType = 0x08000041;

MessageReceiverBroadCastUnregister::~MessageReceiverBroadCastUnregister() = default;

bool MessageReceiverBroadCastUnregister::receive(const ksys::Message& message) {
    if (message.getType().value != cUnregisterMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mPayload.link;
    payload->lock.lock();
    link = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverBroadCastUnregister::resetPayload() {}

}  // namespace uking::action
