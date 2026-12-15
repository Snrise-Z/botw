#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Sends the message that disables locking on to a weak point. The message carries no payload.
class MessageSenderWeakPointLockOnDisable : public uking::act::MessageSender {
public:
    explicit MessageSenderWeakPointLockOnDisable(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderWeakPointLockOnDisable() override;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800002d;
};
KSYS_CHECK_SIZE_NX150(MessageSenderWeakPointLockOnDisable, 0x18);

}  // namespace uking::ai
