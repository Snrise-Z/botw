#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

class MessageSenderBroadCast : public MessageSender {
public:
    MessageSenderBroadCast() : MessageSender(nullptr, cMessageType) {}
    explicit MessageSenderBroadCast(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

    /// The actor reference and the lock that protects it, sent along with broadcast messages.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;

protected:
    static constexpr u32 cMessageType = 0x08000040;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBroadCast, 0x30);

}  // namespace uking::act
