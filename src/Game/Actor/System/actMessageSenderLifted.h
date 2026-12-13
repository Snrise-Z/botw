#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Tells nearby actors that the sending actor has lifted a target.
class MessageSenderLifted : public MessageSender {
public:
    explicit MessageSenderLifted(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x05800000;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderLifted, 0x30);

}  // namespace uking::act
