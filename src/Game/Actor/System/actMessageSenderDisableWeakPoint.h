#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

class MessageSenderDisableWeakPoint : public MessageSender {
public:
    explicit MessageSenderDisableWeakPoint(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800002f;
};
KSYS_CHECK_SIZE_NX150(MessageSenderDisableWeakPoint, 0x18);

}  // namespace uking::act
