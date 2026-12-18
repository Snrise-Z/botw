#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the priest boss's new mode to the actors driven by the boss.
class MessageSenderPriestBossModeChanged : public uking::act::MessageSender {
public:
    explicit MessageSenderPriestBossModeChanged(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderPriestBossModeChanged() override = default;

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ u32 mMode = 0;
        /* 0x08 */ ksys::act::BaseProcLink mLink;
        /* 0x18 */ uking::act::SpinLock mLock;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000db;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPriestBossModeChanged, 0x38);

}  // namespace uking::ai
