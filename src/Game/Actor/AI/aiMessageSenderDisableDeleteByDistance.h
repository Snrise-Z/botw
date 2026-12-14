#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Tells an actor that it must no longer be unloaded when it is far from the player.
class MessageSenderDisableDeleteByDistance : public act::MessageSender {
public:
    explicit MessageSenderDisableDeleteByDistance(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0300000c;
};
KSYS_CHECK_SIZE_NX150(MessageSenderDisableDeleteByDistance, 0x18);

}  // namespace uking::ai
