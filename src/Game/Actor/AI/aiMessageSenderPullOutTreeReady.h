#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the "pull out tree ready" reply to the tree actor. The message carries no payload.
class MessageSenderPullOutTreeReady : public uking::act::MessageSender {
public:
    explicit MessageSenderPullOutTreeReady(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderPullOutTreeReady() override;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800001a;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPullOutTreeReady, 0x18);

}  // namespace uking::ai
