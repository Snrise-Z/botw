#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "lifted" message (0x05800000) sent by MessageSenderLifted. The payload is the
/// link of the actor that was lifted, protected by a spin lock.
class MessageReceiverLifted : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverLifted() override = default;

    int receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /// Link to the actor that was lifted.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverLifted, 0x48);

}  // namespace uking::ai
