#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Tells the actor that it has been blown off, attaching the blow off direction and the rotation
/// speed of its neck as user data.
class GuardianMiniMessageSender : public act::MessageSender {
public:
    explicit GuardianMiniMessageSender(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ sead::Vector3f mVec = sead::Vector3f::zero;
        /* 0x0c */ f32 mValue{};
        /* 0x10 */ bool mFlag{};
        /* 0x14 */ uking::act::SpinLock mLock;
    };
    KSYS_CHECK_SIZE_NX150(Payload, 0x18);

    /* 0x18 */ Payload mPayload;

private:
    // Blow off spin message type.
    static constexpr u32 cMessageType = 0x08000021;
};
KSYS_CHECK_SIZE_NX150(GuardianMiniMessageSender, 0x30);

}  // namespace uking::ai
