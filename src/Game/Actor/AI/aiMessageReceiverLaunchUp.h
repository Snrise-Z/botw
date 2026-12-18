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

/// Receives the "launch up" message (0x080000a9) sent by MessageSenderLaunchUp. The payload
/// carries the link of the actor that should be launched and the position the launch should
/// happen at, protected by a spin lock.
class MessageReceiverLaunchUp : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverLaunchUp() override;

    bool receive(const ksys::Message& message) override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ sead::Vector3f pos;
        /* 0x1c */ uking::act::SpinLock lock;
    };
    KSYS_CHECK_SIZE_NX150(Payload, 0x20);

    /// Link to the actor that should be launched up.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
    /// Position the launch should happen at.
    /* 0x48 */ sead::Vector3f mLaunchPos;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverLaunchUp, 0x58);

}  // namespace uking::ai
