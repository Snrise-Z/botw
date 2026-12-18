#include "Game/Actor/System/actMessageReceiverDamageField.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message type a proper name once the sender is decompiled.
static constexpr u32 cMessageType = 0x08000084;

MessageReceiverDamageField::~MessageReceiverDamageField() = default;

bool MessageReceiverDamageField::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    mValue = payload->value;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
