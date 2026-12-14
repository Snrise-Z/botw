#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the linked actor that it must not return to its roaming area.
class MessageSenderNoRoamReturn : public act::MessageSender {
public:
    explicit MessageSenderNoRoamReturn(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000cb;

    struct Payload {
        /* 0x00 */ u8 value;
        /* 0x04 */ act::SpinLock lock;
    };

    // 0x18
    Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderNoRoamReturn, 0x20);

}  // namespace uking::action
