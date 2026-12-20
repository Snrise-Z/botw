#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends an iron ball control command (position, wait time and target link) to the boss.
class MessageSenderPriestBossIronBallCtrl : public uking::act::MessageSender {
public:
    explicit MessageSenderPriestBossIronBallCtrl(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    MessageSenderPriestBossIronBallCtrl() : uking::act::MessageSender(nullptr, cMessageType) {}

    ~MessageSenderPriestBossIronBallCtrl() override;

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ u32 mCommand = 0;
        /* 0x04 */ sead::Vector3f mPos;
        /* 0x10 */ uking::act::SpinLock mLock;
        /* 0x14 */ s32 mWaitThunderTime = 0;
        /* 0x18 */ ksys::act::BaseProcLink mTargetLink;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000da;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPriestBossIronBallCtrl, 0x40);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_SENDER_PRIEST_BOSS_IRON_BALL_CTRL_EMIT_OUT_OF_LINE_DTOR
inline MessageSenderPriestBossIronBallCtrl::~MessageSenderPriestBossIronBallCtrl() = default;
#endif

}  // namespace uking::ai
