#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverPriestBossIronBallCtrl : public MessageReceiverLink {
public:
    ~MessageReceiverPriestBossIronBallCtrl() override;
    bool receive(const ksys::Message& message) override;

    /// The command of the last message copied into the payload.
    u32 getCommand() const { return mCommand; }
    /// The iron ball's "wait thunder" time copied from the payload.
    s32 getWaitThunderTime() const { return mWaitThunderTime; }

private:
    struct Payload {
        /* 0x00 */ u32 command;
        /* 0x04 */ sead::Vector3f pos;
        /* 0x10 */ SpinLock lock;
        // The iron ball's "wait thunder" time, copied from the sender's IronBallWaitThunderTime
        // param.
        /* 0x14 */ s32 waitThunderTime;
        /* 0x18 */ ksys::act::BaseProcLink link;
    };

    // Unused by decompiled code; preserved so that the fields below keep their offsets.
    /* 0x34 */ u32 _34;
    /* 0x38 */ u32 mCommand;
    /* 0x3c */ sead::Vector3f mPos;
    /* 0x48 */ SpinLock mLock;
    /* 0x4c */ s32 mWaitThunderTime;
    /* 0x50 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossIronBallCtrl, 0x60);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_RECEIVER_PRIEST_BOSS_IRON_BALL_CTRL_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverPriestBossIronBallCtrl::~MessageReceiverPriestBossIronBallCtrl() = default;
#endif

}  // namespace uking::act
