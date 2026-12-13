#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message telling the actors linked to a boss that the boss is asleep.
class MessageSenderBossSleep : public uking::act::MessageSender {
public:
    explicit MessageSenderBossSleep(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800007d;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBossSleep, 0x18);

}  // namespace uking::action
