#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Action/actionMessageSenderCreateAtMtx.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::action {

/// Receives a message that tells this actor to create something at the given matrix.
class MessageReceiverCreateAtMtx : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverCreateAtMtx() override;

    bool receive(const ksys::Message& message) override;

    /// Clears the received flag and the payload that was copied from the message.
    void reset() {
        mReceived = false;
        mLink.reset();
        resetPayload();
    }

    // The matrix and rest distance time are copied out of the sender's payload while its lock is
    // held. The action that owns this receiver reads them to place the actor it creates.
    /* 0x34 */ sead::Matrix34f mMatrix = sead::Matrix34f::ident;
    /* 0x64 */ s32 mRestDistTime = 0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverCreateAtMtx, 0x68);

}  // namespace uking::action
