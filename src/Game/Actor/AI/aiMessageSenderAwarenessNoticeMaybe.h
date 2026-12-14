#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Sends the awareness notice message (0x080000b3) to a linked actor, attaching the actor that
/// should be noticed as user data.
class MessageSenderAwarenessNoticeMaybe : public act::MessageSender {
public:
    explicit MessageSenderAwarenessNoticeMaybe(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    ~MessageSenderAwarenessNoticeMaybe() override;

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000b3;
};
KSYS_CHECK_SIZE_NX150(MessageSenderAwarenessNoticeMaybe, 0x30);

}  // namespace uking::ai
