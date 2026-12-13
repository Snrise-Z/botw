#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends the horse a command that makes it stop.
class MessageSenderHorseRideStop : public act::MessageSender {
public:
    explicit MessageSenderHorseRideStop(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override { return nullptr; }

private:
    static constexpr u32 cMessageType = 0x03800007;
};
KSYS_CHECK_SIZE_NX150(MessageSenderHorseRideStop, 0x18);

}  // namespace uking::action
