#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the towing release notification. The message carries no payload.
class MessageSenderTowingReleaseMaybe : public uking::act::MessageSender {
public:
    explicit MessageSenderTowingReleaseMaybe(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderTowingReleaseMaybe() override = default;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x08000026;
};
KSYS_CHECK_SIZE_NX150(MessageSenderTowingReleaseMaybe, 0x18);

}  // namespace uking::ai
