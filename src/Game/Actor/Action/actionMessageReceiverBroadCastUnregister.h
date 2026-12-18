#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::action {

/// Receives a broadcast message from an actor that wants to unregister itself from an AI.
class MessageReceiverBroadCastUnregister : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBroadCastUnregister() override;
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// The actor that was named by the last received message, together with the lock that
    /// protects it.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x38 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBroadCastUnregister, 0x50);

}  // namespace uking::action
