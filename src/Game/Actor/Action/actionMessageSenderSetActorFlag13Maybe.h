#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the linked actor to set its actor flag 13.
class MessageSenderSetActorFlag13Maybe : public act::MessageSender {
public:
    explicit MessageSenderSetActorFlag13Maybe(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000ce;
};
KSYS_CHECK_SIZE_NX150(MessageSenderSetActorFlag13Maybe, 0x18);

}  // namespace uking::action
