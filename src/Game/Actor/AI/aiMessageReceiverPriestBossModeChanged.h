#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "mode changed" message (0x080000db) sent by MessageSenderPriestBossModeChanged.
class MessageReceiverPriestBossModeChanged : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverPriestBossModeChanged() override;

    bool receive(const ksys::Message& message) override;

private:
    struct Payload {
        /* 0x00 */ u32 mMode;
        /* 0x08 */ ksys::act::BaseProcLink mLink;
        /* 0x18 */ uking::act::SpinLock mLock;
    };

    // No function in the binary reads or writes these four bytes; they are real padding that
    // keeps mMode at 0x38.
    /* 0x34 */ u32 _34;
    /// Mode the boss changed to.
    /* 0x38 */ u32 mMode;
    /// Link to the actor that sent the message.
    /* 0x40 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossModeChanged, 0x50);

}  // namespace uking::ai
