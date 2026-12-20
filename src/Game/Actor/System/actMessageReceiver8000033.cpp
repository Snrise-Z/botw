#include "Game/Actor/System/actMessageReceiver8000033.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message type a proper name once the sender is decompiled.
static constexpr u32 cMessageType = 0x08000033;

bool MessageReceiver8000033::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiver8000033::resetPayload() {}

}  // namespace uking::act
