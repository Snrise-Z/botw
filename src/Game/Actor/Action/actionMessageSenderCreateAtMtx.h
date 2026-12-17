#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::action {

/// Sends a message that tells the recipient to create something at the given matrix.
class MessageSenderCreateAtMtx : public act::MessageSender {
public:
    explicit MessageSenderCreateAtMtx(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

    /// Data attached to outgoing messages. It is written by the sender's owner while holding
    /// mLock and read by the receiver.
    struct Payload {
        /* 0x00 */ sead::Matrix34f mMatrix;
        /* 0x30 */ s32 mRestDistTime;
        /* 0x34 */ uking::act::SpinLock mLock;
    };

private:
    static constexpr u32 cMessageType = 0x0800005d;

    // 0x18
    Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderCreateAtMtx, 0x50);

}  // namespace uking::action
