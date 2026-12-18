#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the wake board crash notification. The message carries no payload.
class MessageSenderWakeBoardCrashMaybe : public uking::act::MessageSender {
public:
    explicit MessageSenderWakeBoardCrashMaybe(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderWakeBoardCrashMaybe() override = default;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x08000025;
};
KSYS_CHECK_SIZE_NX150(MessageSenderWakeBoardCrashMaybe, 0x18);

}  // namespace uking::ai
