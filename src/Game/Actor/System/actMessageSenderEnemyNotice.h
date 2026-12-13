#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::act {

/// Sends an enemy notice message that tells the receiver which target the notifying actor has
/// found, together with the target's position.
class MessageSenderEnemyNotice : public MessageSender {
public:
    explicit MessageSenderEnemyNotice(ksys::MessageTransceiverBase* transceiver)
        : MessageSender(transceiver, cMessageType) {}

    void* getUserData() override { return &mPayload; }

    /// The data attached to outgoing enemy notice messages. It is written by the sender's owner
    /// while holding mLock and read by the receiver.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink targetLink;
        /* 0x10 */ ksys::act::BaseProcLink senderLink;
        /* 0x20 */ u32 value{0x7fffffff};
        /* 0x24 */ u32 command{};
        /* 0x28 */ sead::Vector3f targetPos{sead::Vector3f::zero};
        /* 0x34 */ u8 flag{};
        /* 0x38 */ SpinLock mLock;
    };

    /* 0x18 */ Payload mPayload;

protected:
    static constexpr u32 cMessageType = 0x08000006;
};
KSYS_CHECK_SIZE_NX150(MessageSenderEnemyNotice, 0x58);

}  // namespace uking::act
