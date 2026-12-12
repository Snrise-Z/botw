#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message telling actors to reset themselves when the system resets.
class MessageSenderAlwaysResetAtSystemReset : public uking::act::MessageSender {
public:
    explicit MessageSenderAlwaysResetAtSystemReset(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x03000019;
};
KSYS_CHECK_SIZE_NX150(MessageSenderAlwaysResetAtSystemReset, 0x18);

}  // namespace uking::action
