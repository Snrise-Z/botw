#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the trap activate order message (0x08000029). The payload carries the link of the
/// target that triggered the trap and the link of the actor that gave the order, protected by a
/// spin lock.
class MessageReceiverTrapActivateOrder : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverTrapActivateOrder() override;

    bool receive(const ksys::Message& message) override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink targetLink;
        /* 0x10 */ ksys::act::BaseProcLink commanderLink;
        /* 0x20 */ uking::act::SpinLock lock;
    };

    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
    /* 0x48 */ ksys::act::BaseProcLink mCommanderLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverTrapActivateOrder, 0x58);

}  // namespace uking::ai
