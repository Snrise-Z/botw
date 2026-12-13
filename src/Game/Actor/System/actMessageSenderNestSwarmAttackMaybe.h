#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Sends a message about a swarm creature attacking from a nest.
class MessageSenderNestSwarmAttackMaybe : public MessageSender {
public:
    explicit MessageSenderNestSwarmAttackMaybe(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800000f;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink mTargetLink;
        /* 0x10 */ ksys::act::BaseProcLink mSenderLink;
        /* 0x20 */ u32 mNoticeType;
        /* 0x24 */ u32 mPriority;
        /* 0x28 */ sead::Vector3f mPos;
        /* 0x34 */ SpinLock mLock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderNestSwarmAttackMaybe, 0x50);

}  // namespace uking::act
