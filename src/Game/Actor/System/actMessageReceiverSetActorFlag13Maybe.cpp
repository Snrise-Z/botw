#include "Game/Actor/System/actMessageReceiverSetActorFlag13Maybe.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000ce;

bool MessageReceiverSetActorFlag13Maybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverSetActorFlag13Maybe::resetPayload() {}

}  // namespace uking::act
