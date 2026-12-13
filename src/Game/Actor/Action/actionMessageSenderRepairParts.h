#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the golem's parts actor to repair the parts it owns.
class MessageSenderRepairParts : public act::MessageSender {
public:
    explicit MessageSenderRepairParts(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    void* getUserData() override;

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x0800001f;
};
KSYS_CHECK_SIZE_NX150(MessageSenderRepairParts, 0x30);

}  // namespace uking::action
