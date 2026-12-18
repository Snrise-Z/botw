#include "Game/Actor/System/actMessageReceiverWolfLinkTargetEnd.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message type a proper name once the sender is decompiled.
static constexpr u32 cMessageType = 0x080000b0;

MessageReceiverWolfLinkTargetEnd::~MessageReceiverWolfLinkTargetEnd() = default;

bool MessageReceiverWolfLinkTargetEnd::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverWolfLinkTargetEnd::resetPayload() {}

}  // namespace uking::act
