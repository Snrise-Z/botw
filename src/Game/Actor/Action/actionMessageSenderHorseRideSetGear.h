#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends the horse the gear it should switch to.
class MessageSenderHorseRideSetGear : public act::MessageSender {
public:
    explicit MessageSenderHorseRideSetGear(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    /// The gear is sent as the message's user data value rather than as a pointer.
    void* getUserData() override { return reinterpret_cast<void*>(static_cast<intptr_t>(mGear)); }

    // 0x18
    s32 mGear{};

private:
    static constexpr u32 cMessageType = 0x0380000b;
};
KSYS_CHECK_SIZE_NX150(MessageSenderHorseRideSetGear, 0x20);

}  // namespace uking::action
