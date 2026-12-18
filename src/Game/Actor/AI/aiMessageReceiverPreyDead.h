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

/// Receives the "prey dead" message (0x080000a4) sent by MessageSenderPreyDead.
///
/// The payload is a link to the prey that died, followed by the sender-specific data, which is
/// copied into this object while the payload's spin lock is held.
class MessageReceiverPreyDead : public uking::act::MessageReceiverLink {
public:
    // Defaulted in the header so that ~PreyNormal, which owns a receiver, can inline it.
    ~MessageReceiverPreyDead() override = default;

    bool receive(const ksys::Message& message) override;

private:
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink mLink;
        /* 0x10 */ sead::Vector3f mPreyPos;
        /* 0x1c */ sead::Vector3f mTargetPos;
        /// Only the sender's lock is used; this slot is never touched by the receiver.
        /* 0x28 */ uking::act::SpinLock mLock;
    };

    /// Copy of the payload; its link is only copied into the base link once the whole payload
    /// has been read.
    /* 0x38 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPreyDead, 0x68);

}  // namespace uking::ai
