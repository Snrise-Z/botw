#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the recipient to give up its position on the nav mesh.
class MessageSenderGiveUpPosOnNavMesh : public act::MessageSender {
public:
    explicit MessageSenderGiveUpPosOnNavMesh(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

    struct Payload {
        /* 0x00 */ u8 value;
        /* 0x04 */ act::SpinLock lock;
    };

    // 0x18
    Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000d2;
};
KSYS_CHECK_SIZE_NX150(MessageSenderGiveUpPosOnNavMesh, 0x20);

}  // namespace uking::action
