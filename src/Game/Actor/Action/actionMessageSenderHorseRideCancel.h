#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends the horse a command that cancels its current ride order.
class MessageSenderHorseRideCancel : public act::MessageSender {
public:
    explicit MessageSenderHorseRideCancel(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0380000a;
};
KSYS_CHECK_SIZE_NX150(MessageSenderHorseRideCancel, 0x18);

}  // namespace uking::action
