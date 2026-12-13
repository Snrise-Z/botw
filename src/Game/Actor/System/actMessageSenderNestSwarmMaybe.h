#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Sends a message about a swarm creature from a nest.
class MessageSenderNestSwarmMaybe : public MessageSender {
public:
    explicit MessageSenderNestSwarmMaybe(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x08000010;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink mTargetLink;
        /* 0x10 */ ksys::act::BaseProcLink mSenderLink;
        /* 0x20 */ sead::Vector3f mPos;
        /* 0x2c */ u32 _2c;
        /* 0x30 */ u32 _30;
        /* 0x34 */ u32 _34;
        /* 0x38 */ SpinLock mLock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderNestSwarmMaybe, 0x58);

}  // namespace uking::act
