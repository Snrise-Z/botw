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
        /// Link to the target the swarm should go after.
        /* 0x00 */ ksys::act::BaseProcLink mTargetLink;
        /// Link to the nest that sent the message.
        /* 0x10 */ ksys::act::BaseProcLink mSenderLink;
        /* 0x20 */ sead::Vector3f mTargetPos = sead::Vector3f::zero;
        /* 0x2c */ sead::Vector3f mSenderPos = sead::Vector3f::zero;
        /* 0x38 */ uking::act::SpinLock mLock;
    };

    /// BeeSwarmNormal constructs a full payload, including its own lock. Only the sender's
    /// lock is used while copying the two links and positions from the message.
    /* 0x38 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverNestSwarmMaybe, 0x78);

}  // namespace uking::ai
