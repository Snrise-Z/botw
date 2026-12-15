#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a "lightning stun" message. The message payload carries the link of the actor that
/// should be stunned along with the radius within which the stun is effective.
class MessageSenderLightningStun : public act::MessageSender {
public:
    explicit MessageSenderLightningStun(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

    /// Payload shared with the receiving thread; the link and the radius may only be read while
    /// the lock is held.
    struct Payload {
        // 0x00
        ksys::act::BaseProcLink mLink;
        // 0x10
        f32 mRadius{};
        // 0x14
        act::SpinLock mLock;
    };

    // 0x18
    Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x0800001d;
};
KSYS_CHECK_SIZE_NX150(MessageSenderLightningStun, 0x30);

}  // namespace uking::action
