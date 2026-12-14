#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Sends the demo-call message to the actor registered with the "RegistedActorMessageBroadCastTag"
/// link, attaching its proc link as the message's user data.
class MessageSenderDemoCall : public act::MessageSender {
public:
    explicit MessageSenderDemoCall(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override { return &mPayload; }

    /// The actor reference and the lock that protects it, sent along with the message.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ act::SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x08000044;
};
KSYS_CHECK_SIZE_NX150(MessageSenderDemoCall, 0x30);

}  // namespace uking::ai
