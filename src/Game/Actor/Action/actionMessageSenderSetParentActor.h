#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the linked actor to treat this actor as its parent.
class MessageSenderSetParentActor : public act::MessageSender {
public:
    /// Payload shared with the receiving thread: the parent actor link is only valid while the
    /// lock is held.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink mProcLink;
        /* 0x10 */ act::SpinLock mLock;
    };

    explicit MessageSenderSetParentActor(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {
        mPayload.mLock.lock();
        mPayload.mProcLink.acquire(&actor, false);
        mPayload.mLock.unlock();
    }

    ~MessageSenderSetParentActor() override = default;

    void* getUserData() override { return &mPayload; }

    // 0x18
    Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000cc;
};
KSYS_CHECK_SIZE_NX150(MessageSenderSetParentActor, 0x30);

}  // namespace uking::action
