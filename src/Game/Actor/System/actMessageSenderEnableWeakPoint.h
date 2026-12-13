#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

/// Tells nearby actors that the sender's weak point is exposed.
class MessageSenderEnableWeakPoint : public MessageSender {
public:
    explicit MessageSenderEnableWeakPoint(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x08000030;
};
KSYS_CHECK_SIZE_NX150(MessageSenderEnableWeakPoint, 0x18);

}  // namespace uking::act
