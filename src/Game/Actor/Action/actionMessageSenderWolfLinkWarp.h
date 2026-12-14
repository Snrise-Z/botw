#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::action {

/// Sends the wolf-link warp message (0x080000a8) to the WolfLinkMgr. The payload carries the
/// warp type that the manager's message receiver reads.
class MessageSenderWolfLinkWarp : public uking::act::MessageSender {
public:
    explicit MessageSenderWolfLinkWarp(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override { return &mWarpType; }

    /// The wolf-link warp message type.
    static constexpr u32 cMessageType = 0x080000a8;

    // 0x18: the warp type sent as the message payload
    s32 mWarpType = 0;
    // 0x1c
    uking::act::SpinLock mLock;
};
KSYS_CHECK_SIZE_NX150(MessageSenderWolfLinkWarp, 0x20);

}  // namespace uking::action
