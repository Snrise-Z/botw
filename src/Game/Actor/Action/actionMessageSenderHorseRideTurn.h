#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends the horse the direction it should turn towards.
class MessageSenderHorseRideTurn : public act::MessageSender {
public:
    /// Payload shared with the receiving thread: the direction is only valid while the critical
    /// section is held.
    struct Data {
        // 0x00
        sead::CriticalSection mCriticalSection;
        // 0x40
        sead::Vector3f mDirection;
    };

    explicit MessageSenderHorseRideTurn(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override { return &mData; }

    // 0x18
    Data mData;

private:
    static constexpr u32 cMessageType = 0x03800005;
};
KSYS_CHECK_SIZE_NX150(MessageSenderHorseRideTurn, 0x68);

}  // namespace uking::action
