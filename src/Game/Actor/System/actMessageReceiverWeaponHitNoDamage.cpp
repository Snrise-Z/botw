#include "Game/Actor/System/actMessageReceiverWeaponHitNoDamage.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000b5;

bool MessageReceiverWeaponHitNoDamage::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverWeaponHitNoDamage::resetPayload() {}

}  // namespace uking::act
