#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::action {

/// Sends a message that tells the ref-actor area to teach the player about an area.
class MessageSenderTeachPlayerInArea : public act::MessageSender {
public:
    explicit MessageSenderTeachPlayerInArea(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}
    ~MessageSenderTeachPlayerInArea() override = default;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x0b800000;
};
KSYS_CHECK_SIZE_NX150(MessageSenderTeachPlayerInArea, 0x30);

}  // namespace uking::action
