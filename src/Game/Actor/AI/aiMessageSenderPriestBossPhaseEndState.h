#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the priest boss's phase end state (the next phase and its command) to the boss's actors.
class MessageSenderPriestBossPhaseEndState : public uking::act::MessageSender {
public:
    explicit MessageSenderPriestBossPhaseEndState(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderPriestBossPhaseEndState() override;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000dc;

    struct Payload {
        /* 0x00 */ s32 mPhaseIndex = 0;
        /* 0x04 */ u32 mCommand = 0;
        /* 0x08 */ ksys::act::BaseProcLink mLink;
        /* 0x18 */ uking::act::SpinLock mLock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPriestBossPhaseEndState, 0x38);

}  // namespace uking::ai
