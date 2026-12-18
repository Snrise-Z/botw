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

/// Receives the nest swarm message (0x08000010) sent by MessageSenderNestSwarmMaybe. The payload
/// carries the link of the swarm's target, the link of the sending nest and both positions,
/// protected by a spin lock.
class MessageReceiverNestSwarmMaybe : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverNestSwarmMaybe() override;

    bool receive(const ksys::Message& message) override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink mTargetLink;
        /* 0x10 */ ksys::act::BaseProcLink mSenderLink;
        /* 0x20 */ sead::Vector3f mTargetPos;
        /* 0x2c */ sead::Vector3f mSenderPos;
        /* 0x38 */ uking::act::SpinLock mLock;
    };

    /// Link to the target the swarm should go after.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
    /// Link to the nest that sent the message.
    /* 0x48 */ ksys::act::BaseProcLink mSenderLink;
    /// Position of the target the swarm should go after.
    /* 0x58 */ sead::Vector3f mTargetPos;
    /// Position of the sending nest actor.
    /* 0x64 */ sead::Vector3f mSenderPos;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverNestSwarmMaybe, 0x70);

}  // namespace uking::ai
