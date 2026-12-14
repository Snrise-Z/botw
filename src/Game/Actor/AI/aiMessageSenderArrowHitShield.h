#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Tells an actor that an arrow hit its shield. The message carries no user data.
class MessageSenderArrowHitShield : public act::MessageSender {
public:
    explicit MessageSenderArrowHitShield(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000bb;
};
KSYS_CHECK_SIZE_NX150(MessageSenderArrowHitShield, 0x18);

}  // namespace uking::ai
