#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverPriestBossBananaMode : public MessageReceiverLink {
public:
    ~MessageReceiverPriestBossBananaMode() override = default;
    bool receive(const ksys::Message& message) override;

    /// The command of the last message copied into the payload.
    u32 getCommand() const { return mCommand; }
    /// The flag of the last message copied into the payload.
    u8 getFlag() const { return mFlag; }

private:
    struct Payload {
        /* 0x00 */ u8 flag;
        /* 0x04 */ u32 command;
        /* 0x08 */ SpinLock lock;
    };

    /* 0x34 */ u8 mFlag;
    /* 0x38 */ u32 mCommand;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossBananaMode, 0x40);

}  // namespace uking::act
