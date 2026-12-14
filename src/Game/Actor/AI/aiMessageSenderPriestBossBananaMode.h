#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the priest boss's banana mode command to the actors driven by the boss.
class MessageSenderPriestBossBananaMode : public uking::act::MessageSender {
public:
    explicit MessageSenderPriestBossBananaMode(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000d8;

    struct Payload {
        /* 0x00 */ bool mFlag = true;
        /* 0x04 */ u32 mCommand = 0;
        /* 0x08 */ uking::act::SpinLock mLock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPriestBossBananaMode, 0x28);

}  // namespace uking::ai
