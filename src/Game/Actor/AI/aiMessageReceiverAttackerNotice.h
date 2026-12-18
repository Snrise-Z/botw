#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the attacker notice message (0x08000017) sent by a root AI, which describes an
/// attacker, the actor it attacked and where the attack happened.
class MessageReceiverAttackerNotice : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverAttackerNotice() override;

    bool receive(const ksys::Message& message) override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink senderLink;
        /* 0x10 */ ksys::act::BaseProcLink targetLink;
        /* 0x20 */ sead::Matrix34f targetMtx;
        /* 0x50 */ uking::act::SpinLock lock;
    };

    /* 0x38 */ ksys::act::BaseProcLink mSenderLink;
    /* 0x48 */ ksys::act::BaseProcLink mTargetLink;
    /* 0x58 */ sead::Matrix34f mTargetMtx;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverAttackerNotice, 0x88);

}  // namespace uking::ai
