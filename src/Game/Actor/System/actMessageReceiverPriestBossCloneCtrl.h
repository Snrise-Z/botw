#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverPriestBossCloneCtrl : public MessageReceiverLink {
public:
    ~MessageReceiverPriestBossCloneCtrl() override;
    bool receive(const ksys::Message& message) override;

private:
    friend class PriestBossCloneCtrl;

    struct Payload {
        /* 0x00 */ u32 command;
        /* 0x08 */ ksys::act::BaseProcLink link;
        /* 0x18 */ u8 isDone;
        /* 0x1c */ SpinLock lock;
    };

    // Unused by decompiled code; preserved so that the fields below keep their offsets.
    /* 0x34 */ u32 _34;
    /* 0x38 */ u32 mCommand = 0;
    /* 0x40 */ ksys::act::BaseProcLink mTargetLink;
    /* 0x50 */ u8 mIsDone = 0;
    /* 0x54 */ volatile u32 mReserved = 0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossCloneCtrl, 0x58);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_RECEIVER_PRIEST_BOSS_CLONE_CTRL_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverPriestBossCloneCtrl::~MessageReceiverPriestBossCloneCtrl() = default;
#endif

}  // namespace uking::act
