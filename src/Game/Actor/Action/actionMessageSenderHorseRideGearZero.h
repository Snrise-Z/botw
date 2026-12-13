#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends the horse the "gear zero" command, which makes it stop.
class MessageSenderHorseRideGearZero : public act::MessageSender {
public:
    explicit MessageSenderHorseRideGearZero(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override { return nullptr; }

private:
    static constexpr u32 cMessageType = 0x0380000c;
};
KSYS_CHECK_SIZE_NX150(MessageSenderHorseRideGearZero, 0x18);

}  // namespace uking::action
