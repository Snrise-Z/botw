#include "Game/Actor/System/actMessageReceiverOnBoardMaybe.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000cf;

MessageReceiverOnBoardMaybe::~MessageReceiverOnBoardMaybe() = default;

bool MessageReceiverOnBoardMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mPayload = payload->value;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverOnBoardMaybe::resetPayload() {}

}  // namespace uking::act
