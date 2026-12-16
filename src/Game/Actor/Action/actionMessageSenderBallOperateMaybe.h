#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message to actors that can pick up and throw an operated iron ball.
class MessageSenderBallOperateMaybe : public uking::act::MessageSender {
public:
    explicit MessageSenderBallOperateMaybe(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderBallOperateMaybe() override;

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink mLink;
        /* 0x10 */ ksys::act::BaseProcLink mOwnerLink;
        /* 0x20 */ sead::Vector3f mBallPos;
        /* 0x2c */ sead::Vector3f mAngle;
        /* 0x38 */ sead::Vector3f mCenterPos;
        /* 0x44 */ s32 mWaitTime;
        /* 0x48 */ s32 mCommand;
        /* 0x4c */ s32 mLevel;
        /* 0x50 */ uking::act::SpinLock mLock;
    };

private:
    static constexpr u32 cMessageType = 0x08000037;

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBallOperateMaybe, 0x70);

}  // namespace uking::action
