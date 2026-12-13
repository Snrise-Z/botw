#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that tells the linked actor to pull out the object it is holding.
class MessageSenderPullOut : public act::MessageSender {
public:
    explicit MessageSenderPullOut(ksys::act::Actor& actor);

    void* getUserData() override;

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x0800001b;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPullOut, 0x30);

}  // namespace uking::action
