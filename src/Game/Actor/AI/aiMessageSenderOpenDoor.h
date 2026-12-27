#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends a message telling the linked door actor to open.
class MessageSenderOpenDoor : public uking::act::MessageSender {
public:
    explicit MessageSenderOpenDoor(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderOpenDoor() override;

    void* getUserData() override;
    void setRequester(ksys::act::Actor* actor) {
        mRequester.mLock.lock();
        mRequester.mLink.acquire(actor, false);
        mRequester.mLock.unlock();
    }

private:
    static constexpr u32 cMessageType = 0x08000009;

    /// The door is the recipient; the payload identifies the actor asking it to open.
    /* 0x18 */ act::LockedProcLink mRequester;
};
KSYS_CHECK_SIZE_NX150(MessageSenderOpenDoor, 0x30);

}  // namespace uking::ai
