#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends a message telling the linked door actor to open.
class MessageSenderOpenDoor : public uking::act::MessageSender {
public:
    explicit MessageSenderOpenDoor(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderOpenDoor() override;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x08000009;

    /// Payload: the link to the door actor.
    /* 0x18 */ ksys::act::BaseProcLink mDoorLink;
};
KSYS_CHECK_SIZE_NX150(MessageSenderOpenDoor, 0x28);

}  // namespace uking::ai
