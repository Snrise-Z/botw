#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the recipient's AI to move on to the next sequence.
class MessageSenderSeqNext : public act::MessageSender {
public:
    explicit MessageSenderSeqNext(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000a6;
};
KSYS_CHECK_SIZE_NX150(MessageSenderSeqNext, 0x18);

}  // namespace uking::action
