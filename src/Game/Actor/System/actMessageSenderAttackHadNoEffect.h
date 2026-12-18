#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

class MessageSenderAttackHadNoEffect : public MessageSender {
public:
    explicit MessageSenderAttackHadNoEffect(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {
        mPayload.lock.lock();
        mPayload.link.acquire(&actor, false);
        mPayload.lock.unlock();
    }

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x0800006e;
};
KSYS_CHECK_SIZE_NX150(MessageSenderAttackHadNoEffect, 0x30);

}  // namespace uking::act
