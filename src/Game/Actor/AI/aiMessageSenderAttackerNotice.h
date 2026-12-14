#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Sends the attacker notice message (0x08000017) to a root AI, attaching the attacker, the
/// actor it attacked and the attack's transform as user data.
class MessageSenderAttackerNotice : public act::MessageSender {
public:
    explicit MessageSenderAttackerNotice(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    ~MessageSenderAttackerNotice() override;

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink senderLink;
        /* 0x10 */ ksys::act::BaseProcLink targetLink;
        /* 0x20 */ sead::Matrix34f targetMtx;
        /* 0x50 */ uking::act::SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x08000017;
};
KSYS_CHECK_SIZE_NX150(MessageSenderAttackerNotice, 0x70);

}  // namespace uking::ai
