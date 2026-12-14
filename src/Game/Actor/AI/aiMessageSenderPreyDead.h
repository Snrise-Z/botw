#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::ai {

/// Sends the "prey dead" message, carrying a link to the dying prey actor.
class MessageSenderPreyDead : public uking::act::MessageSender {
public:
    explicit MessageSenderPreyDead(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderPreyDead() override = default;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000a4;

    /// Payload: the link to the prey actor, followed by the sender-specific data.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink mLink;
        /* 0x10 */ u8 _10[0x20];
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPreyDead, 0x48);

}  // namespace uking::ai
