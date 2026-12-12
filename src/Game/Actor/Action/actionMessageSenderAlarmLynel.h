#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends an alarm message to a Lynel and the actors linked to it.
class MessageSenderAlarmLynel : public uking::act::MessageSender {
public:
    explicit MessageSenderAlarmLynel(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000ac;

    struct Payload {
        /* 0x00 */ u32 value;
        /* 0x04 */ uking::act::SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderAlarmLynel, 0x20);

}  // namespace uking::action
