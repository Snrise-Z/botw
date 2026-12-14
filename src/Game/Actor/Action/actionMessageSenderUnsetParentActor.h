#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the linked actor to stop treating this actor as its parent.
class MessageSenderUnsetParentActor : public act::MessageSender {
public:
    explicit MessageSenderUnsetParentActor(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderUnsetParentActor() override = default;

    void* getUserData() override { return nullptr; }

private:
    static constexpr u32 cMessageType = 0x080000cd;
};
KSYS_CHECK_SIZE_NX150(MessageSenderUnsetParentActor, 0x18);

}  // namespace uking::action
