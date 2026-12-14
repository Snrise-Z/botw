#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the linked actor whether someone is on board it.
class MessageSenderOnBoardMaybe : public act::MessageSender {
public:
    explicit MessageSenderOnBoardMaybe(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ u8 value;
        /* 0x04 */ uking::act::SpinLock lock;
    };

    // 0x18
    Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000cf;
};
KSYS_CHECK_SIZE_NX150(MessageSenderOnBoardMaybe, 0x20);

}  // namespace uking::action
