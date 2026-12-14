#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Tells an AI that an actor wants to unregister itself from the AI's registered actor set,
/// attaching the actor's proc link as user data.
class MessageSenderBroadCastUnregister : public act::MessageSender {
public:
    explicit MessageSenderBroadCastUnregister(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    ~MessageSenderBroadCastUnregister() override;

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x08000041;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBroadCastUnregister, 0x30);

}  // namespace uking::ai
