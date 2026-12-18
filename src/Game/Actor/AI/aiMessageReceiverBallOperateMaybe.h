#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "ball operated" message sent to actors that can be picked up and thrown.
/// The payload provides the ball's position, the throw angle, the orbit centre and the
/// operation mode that the owning AI should react to.
class MessageReceiverBallOperateMaybe : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBallOperateMaybe() override;

    bool receive(const ksys::Message& message) override;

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
    KSYS_CHECK_SIZE_NX150(Payload, 0x58);

    /// Clears the received flag and the link to the sender.
    void reset() {
        mReceived = false;
        mLink.reset();
    }

    /// Copy of the payload's link, which refers to the actor that sent the message; the base
    /// class's mLink is acquired from the same link.
    /* 0x38 */ ksys::act::BaseProcLink mSenderLink;
    /* 0x48 */ ksys::act::BaseProcLink mOwnerLink;
    /* 0x58 */ sead::Vector3f mBallPos = sead::Vector3f::zero;
    /* 0x64 */ sead::Vector3f mAngle;
    /* 0x70 */ sead::Vector3f mCenterPos;
    /* 0x7c */ s32 mWaitTime = 0;
    /* 0x80 */ s32 mCommand = 0;
    /* 0x84 */ s32 mLevel = 0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBallOperateMaybe, 0x88);

}  // namespace uking::ai
