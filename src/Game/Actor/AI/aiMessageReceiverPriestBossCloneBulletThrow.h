#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "clone bullet throw" message (0x080000d4) sent by
/// MessageSenderPriestBossCloneBulletThrow.
class MessageReceiverPriestBossCloneBulletThrow : public uking::act::MessageReceiverLink {
    friend class PriestBossCloneBulletRoot;

    ~MessageReceiverPriestBossCloneBulletThrow() override;

    bool receive(const ksys::Message& message) override;

private:
    struct Payload {
        /* 0x00 */ u32 mCommand = 0;
        /* 0x08 */ ksys::act::BaseProcLink mCloneLink;
        /* 0x18 */ ksys::act::BaseProcLink mBulletLink;
        /* 0x28 */ sead::Vector3f mPos;
        /// Only the sender's lock is used; this slot is never touched by the receiver.
        /* 0x34 */ uking::act::SpinLock mLock;
        /* 0x38 */ u32 mReserved = 0;
    };

    /// Copy of the payload.
    /* 0x38 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossCloneBulletThrow, 0x78);

}  // namespace uking::ai
