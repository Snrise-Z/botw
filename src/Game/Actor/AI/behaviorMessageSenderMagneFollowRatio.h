#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking {
class MessageReceiverMagneFollowRatio;
}

namespace uking::behavior {

/// Sends the magnet follow ratio to the parts actor the behavior is attached to.
class MessageSenderMagneFollowRatio : public act::MessageSender {
public:
    explicit MessageSenderMagneFollowRatio(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override { return &mFollowRatio; }

    // 0x18
    f32 mFollowRatio = 1.0f;

private:
    friend class uking::MessageReceiverMagneFollowRatio;

    static constexpr u32 cMessageType = 0x080000b1;
};
KSYS_CHECK_SIZE_NX150(MessageSenderMagneFollowRatio, 0x20);

}  // namespace uking::behavior
