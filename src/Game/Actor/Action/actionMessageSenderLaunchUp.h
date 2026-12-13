#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a "launch the player" message. The message payload carries the link of the actor that
/// should be launched along with the position the launch should happen at.
class MessageSenderLaunchUp : public act::MessageSender {
public:
    explicit MessageSenderLaunchUp(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override { return &mPayload; }

    struct Payload {
        // 0x00
        ksys::act::BaseProcLink link;
        // 0x10
        sead::Vector3f pos = sead::Vector3f::zero;
        // 0x1c
        uking::act::SpinLock lock;
    };
    KSYS_CHECK_SIZE_NX150(Payload, 0x20);

    // 0x18
    Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000a9;
};
KSYS_CHECK_SIZE_NX150(MessageSenderLaunchUp, 0x38);

}  // namespace uking::action
