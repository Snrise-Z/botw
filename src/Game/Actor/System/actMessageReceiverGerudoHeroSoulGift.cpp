#include "Game/Actor/System/actMessageReceiverGerudoHeroSoulGift.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x0800009b;

MessageReceiverGerudoHeroSoulGift::~MessageReceiverGerudoHeroSoulGift() = default;

bool MessageReceiverGerudoHeroSoulGift::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
