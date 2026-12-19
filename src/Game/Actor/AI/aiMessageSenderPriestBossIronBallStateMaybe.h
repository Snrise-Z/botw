#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the current iron ball slot state to the boss's giant stage rotation child.
class MessageSenderPriestBossIronBallStateMaybe : public uking::act::MessageSender {
public:
    explicit MessageSenderPriestBossIronBallStateMaybe(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ uking::act::SpinLock mLock;
        /* 0x04 */ u32 mCommand = 1;
        /* 0x08 */ s32 mState = -1;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000de;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPriestBossIronBallStateMaybe, 0x28);

}  // namespace uking::ai

namespace uking::act {

/// Stores @a value and @a index in the sender's payload under its spin lock and resets the
/// command to @a value.
void storeValueAndIndexUnderSpinLock(uking::ai::MessageSenderPriestBossIronBallStateMaybe* sender,
                                     const s32* value, s32 index);

}  // namespace uking::act
