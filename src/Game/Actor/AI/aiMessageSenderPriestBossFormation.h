#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends a priest boss formation slot (an index and the actor occupying it) to the boss.
class MessageSenderPriestBossFormation : public uking::act::MessageSender {
public:
    explicit MessageSenderPriestBossFormation(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderPriestBossFormation() override;

    void* getUserData() override;

private:
    friend class PriestBossFormation;

    static constexpr u32 cMessageType = 0x080000d3;

    struct Slot {
        /* 0x00 */ u32 mIndex = 0;
        /* 0x08 */ ksys::act::BaseProcLink mLink;
    };

    struct Payload {
        /* 0x00 */ Slot mSlot;
        /* 0x18 */ uking::act::SpinLock mLock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPriestBossFormation, 0x38);

}  // namespace uking::ai
