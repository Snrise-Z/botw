#include "Game/Actor/System/actMessageReceiverWolfLinkTargetStart.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message type a proper name once the sender is decompiled.
static constexpr u32 cMessageType = 0x080000af;

MessageReceiverWolfLinkTargetStart::~MessageReceiverWolfLinkTargetStart() = default;

bool MessageReceiverWolfLinkTargetStart::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverWolfLinkTargetStart::resetPayload() {}

}  // namespace uking::act
