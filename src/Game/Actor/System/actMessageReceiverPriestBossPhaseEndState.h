#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverPriestBossPhaseEndState : public MessageReceiverLink {
public:
    ~MessageReceiverPriestBossPhaseEndState() override;
    bool receive(const ksys::Message& message) override;

    /// The phase index of the last message copied into the payload.
    s32 getPhaseIndex() const { return mPhaseIndex; }
    /// The command of the last message copied into the payload.
    u32 getCommand() const { return mCommand; }

private:
    struct Payload {
        /* 0x00 */ s32 phaseIndex;
        /* 0x04 */ u32 command;
        /* 0x08 */ ksys::act::BaseProcLink link;
        /* 0x18 */ SpinLock lock;
    };

    // Unused by decompiled code; preserved so that the fields below keep their offsets.
    /* 0x34 */ u32 _34;
    /* 0x38 */ s32 mPhaseIndex;
    /* 0x3c */ u32 mCommand;
    /* 0x40 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossPhaseEndState, 0x50);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_RECEIVER_PRIEST_BOSS_PHASE_END_STATE_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverPriestBossPhaseEndState::~MessageReceiverPriestBossPhaseEndState() = default;
#endif

}  // namespace uking::act
