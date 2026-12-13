#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::action {

/// Sends a message that asks the linked actor to cancel what it is currently doing.
class MessageSenderCallCancelMaybe : public act::MessageSender {
public:
    explicit MessageSenderCallCancelMaybe(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}
    ~MessageSenderCallCancelMaybe() override {}

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x08000008;
};
KSYS_CHECK_SIZE_NX150(MessageSenderCallCancelMaybe, 0x30);

}  // namespace uking::action
