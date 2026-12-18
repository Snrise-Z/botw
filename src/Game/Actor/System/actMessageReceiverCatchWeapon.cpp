#include "Game/Actor/System/actMessageReceiverCatchWeapon.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x0800001e;

MessageReceiverCatchWeapon::MessageReceiverCatchWeapon() {
    constructLockedProcLink(mLockedProcLink.data());
}

MessageReceiverCatchWeapon::~MessageReceiverCatchWeapon() {
    mLockedProcLink.destruct();
}

bool MessageReceiverCatchWeapon::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    copyLockedProcLink(*payload, mLockedProcLink.data()->mLink);
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
