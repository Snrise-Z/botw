#include "Game/Actor/System/actMessageReceiverRepairWeapon.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x08000022;

MessageReceiverRepairWeapon::~MessageReceiverRepairWeapon() = default;

bool MessageReceiverRepairWeapon::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverRepairWeapon::resetPayload() {}

}  // namespace uking::act
