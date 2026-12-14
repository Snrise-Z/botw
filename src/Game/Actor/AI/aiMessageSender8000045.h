#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Sends message 0x08000045 to a receive-check AI. The message carries no user data.
class MessageSender8000045 : public act::MessageSender {
public:
    explicit MessageSender8000045(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x08000045;
};
KSYS_CHECK_SIZE_NX150(MessageSender8000045, 0x18);

}  // namespace uking::ai
