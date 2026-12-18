#include "Game/Actor/System/actMessageReceiverSetParentActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000cc;

MessageReceiverSetParentActor::~MessageReceiverSetParentActor() = default;

bool MessageReceiverSetParentActor::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mParentLink;
    payload->lock.lock();
    link = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverSetParentActor::resetPayload() {}

}  // namespace uking::act
