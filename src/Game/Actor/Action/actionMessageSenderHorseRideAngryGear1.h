#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends the horse a command that makes it ride at gear one while angry.
class MessageSenderHorseRideAngryGear1 : public act::MessageSender {
public:
    explicit MessageSenderHorseRideAngryGear1(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0380000d;
};
KSYS_CHECK_SIZE_NX150(MessageSenderHorseRideAngryGear1, 0x18);

}  // namespace uking::action
