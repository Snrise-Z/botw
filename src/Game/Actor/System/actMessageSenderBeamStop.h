#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

class MessageSenderBeamStop : public MessageSender {
public:
    explicit MessageSenderBeamStop(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x08000039;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBeamStop, 0x18);

}  // namespace uking::act
