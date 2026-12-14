#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends a "clone bullet throw" message that tells a thrown clone and its bullet where to go.
class MessageSenderPriestBossCloneBulletThrow : public uking::act::MessageSender {
public:
    explicit MessageSenderPriestBossCloneBulletThrow(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    MessageSenderPriestBossCloneBulletThrow() : uking::act::MessageSender(nullptr, cMessageType) {}

    ~MessageSenderPriestBossCloneBulletThrow() override;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000d4;

    struct Payload {
        /* 0x00 */ u32 mCommand = 0;
        /* 0x08 */ ksys::act::BaseProcLink mCloneLink;
        /* 0x18 */ ksys::act::BaseProcLink mBulletLink;
        /// Target position for the command; zero when the command does not carry one.
        /* 0x28 */ sead::Vector3f mPos;
        /* 0x34 */ uking::act::SpinLock mLock;
        /// Always zero: only the sender construction writes it.
        /* 0x38 */ u32 mReserved = 0;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPriestBossCloneBulletThrow, 0x58);

}  // namespace uking::ai
