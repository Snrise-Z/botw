#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::action {

/// Sends a message that tells the recipient to take damage from the damage field.
class MessageSenderDamageField : public act::MessageSender {
public:
    explicit MessageSenderDamageField(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

private:
    friend class DamageField;

    static constexpr u32 cMessageType = 0x08000084;

    struct Payload {
        /* 0x00 */ u32 value;
    };

    // 0x18
    Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderDamageField, 0x20);

}  // namespace uking::action
