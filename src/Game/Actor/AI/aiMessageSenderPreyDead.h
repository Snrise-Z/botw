#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::ai {

/// Sends the "prey dead" message, carrying a link to the dying prey actor.
class MessageSenderPreyDead : public uking::act::MessageSender {
public:
    explicit MessageSenderPreyDead(ksys::act::Actor& actor)
        : uking::act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderPreyDead() override = default;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000a4;

    /// Payload: the link to the prey actor, followed by the sender-specific data.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink mLink;
        /// World position of the prey the message is about.
        /* 0x10 */ sead::Vector3f mPreyPos;
        /// Position passed by the sender's caller, i.e. the prey's current target.
        /* 0x1c */ sead::Vector3f mTargetPos;
        /* 0x28 */ uking::act::SpinLock mLock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPreyDead, 0x48);

}  // namespace uking::ai
