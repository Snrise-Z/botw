#include "Game/Actor/System/actMessageReceiverAttackGuarded.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x0800003f;

MessageReceiverAttackGuarded::~MessageReceiverAttackGuarded() = default;

bool MessageReceiverAttackGuarded::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
