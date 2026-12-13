#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::action {

/// Sends a message that makes the linked actor notice a target.
class MessageSenderTargetNotice : public act::MessageSender {
public:
    explicit MessageSenderTargetNotice(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override { return &mTargetLink; }

    // 0x18
    act::LockedProcLink mTargetLink;

private:
    static constexpr u32 cMessageType = 0x08000007;
};
KSYS_CHECK_SIZE_NX150(MessageSenderTargetNotice, 0x30);

}  // namespace uking::action
