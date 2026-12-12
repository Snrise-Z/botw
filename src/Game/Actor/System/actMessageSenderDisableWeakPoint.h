#pragma once

#include "Game/Actor/System/actMessageSender.h"

namespace uking::act {

class MessageSenderDisableWeakPoint : public MessageSender {
public:
    explicit MessageSenderDisableWeakPoint(ksys::act::Actor& actor)
        : MessageSender(actor, cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800002f;
};
KSYS_CHECK_SIZE_NX150(MessageSenderDisableWeakPoint, 0x18);

}  // namespace uking::act
