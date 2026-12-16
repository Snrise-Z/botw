#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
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

    int receive(const ksys::Message& message) override;

    /// Clears the received flag and the link to the sender.
    void reset() {
        mReceived = false;
        mLink.reset();
    }

    /// Copy of the link to the actor that sent the message.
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
