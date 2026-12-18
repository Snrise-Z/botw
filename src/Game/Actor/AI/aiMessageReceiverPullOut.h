#pragma once

#include <prim/seadStorageFor.h>
#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "pull out" message (0x0800001b) sent by action::MessageSenderPullOut, which asks
/// the receiver to pull out the object it is holding.
class MessageReceiverPullOut : public uking::act::MessageReceiverLink {
public:
    MessageReceiverPullOut();
    ~MessageReceiverPullOut() override;

    bool receive(const ksys::Message& message) override;

private:
    /// Link to the actor that sent the message.
    // Held in raw storage because the constructor initialises the link with
    // constructLockedProcLink() instead of letting the member be constructed implicitly.
    /* 0x38 */ sead::StorageFor<uking::act::LockedProcLink> mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPullOut, 0x50);

}  // namespace uking::ai
