#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the message that enables locking on to a weak point. The message carries no payload.
class MessageSenderWeakPointLockOnEnable : public uking::act::MessageSender {
public:
    explicit MessageSenderWeakPointLockOnEnable(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderWeakPointLockOnEnable() override;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800002e;
};
KSYS_CHECK_SIZE_NX150(MessageSenderWeakPointLockOnEnable, 0x18);

}  // namespace uking::ai
