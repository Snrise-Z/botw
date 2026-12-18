#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "iron ball state" message (0x080000de) sent by
/// MessageSenderPriestBossIronBallStateMaybe.
class MessageReceiverPriestBossIronBallStateMaybe : public uking::act::MessageReceiverLink {
public:
    struct Payload {
        /* 0x00 */ uking::act::SpinLock mLock;
        /* 0x04 */ u32 mCommand;
        /* 0x08 */ s32 mState;
    };

    ~MessageReceiverPriestBossIronBallStateMaybe() override;

    bool receive(const ksys::Message& message) override;

private:
    /// State of the iron ball slots, copied from the payload.
    /* 0x34 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossIronBallStateMaybe, 0x40);

/// Copies the state stored in @a src into @a dst while holding @a src's spin lock.
void copyIronBallStateUnderSpinLock(const MessageReceiverPriestBossIronBallStateMaybe::Payload& src,
                                    MessageReceiverPriestBossIronBallStateMaybe::Payload& dst);

}  // namespace uking::ai
