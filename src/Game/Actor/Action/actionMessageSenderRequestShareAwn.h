#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that asks the linked actor to share its "awn" data with the sender.
class MessageSenderRequestShareAwn : public act::MessageSender {
public:
    explicit MessageSenderRequestShareAwn(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {
        mProcLink.mLock.lock();
        mProcLink.mLink.acquire(&actor, false);
        mProcLink.mLock.unlock();
    }

    void* getUserData() override;

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x080000bf;
};
KSYS_CHECK_SIZE_NX150(MessageSenderRequestShareAwn, 0x30);

}  // namespace uking::action
