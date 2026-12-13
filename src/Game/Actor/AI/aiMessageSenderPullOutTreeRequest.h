#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the "pull out tree" request to the tree actor, attaching the requesting actor's link
/// so that the tree can send its reply back.
class MessageSenderPullOutTreeRequest : public act::MessageSender {
public:
    explicit MessageSenderPullOutTreeRequest(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {
        mPayload.mLock.lock();
        mPayload.mLink.acquire(&actor, false);
        mPayload.mLock.unlock();
    }
    ~MessageSenderPullOutTreeRequest() override;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x08000018;

    /* 0x18 */ act::LockedProcLink mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPullOutTreeRequest, 0x30);

}  // namespace uking::ai
