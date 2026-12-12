#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message telling the actors linked to a boss that the boss just woke up.
class MessageSenderBossAwake : public uking::act::MessageSender {
public:
    explicit MessageSenderBossAwake(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800007e;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBossAwake, 0x18);

}  // namespace uking::action
