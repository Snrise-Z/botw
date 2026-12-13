#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the target notice message (0x08000007) sent by MessageSenderTargetNotice.
/// The payload is the target's proc link, protected by a spin lock.
class MessageReceiverTargetNotice : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverTargetNotice() override;

    int receive(const ksys::Message& message) override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverTargetNotice, 0x48);

}  // namespace uking::ai
