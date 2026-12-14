#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Tells an actor that it may be unloaded once it is far enough from the player.
class MessageSenderEnableDeleteByDistance : public act::MessageSender {
public:
    explicit MessageSenderEnableDeleteByDistance(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0300000d;
};
KSYS_CHECK_SIZE_NX150(MessageSenderEnableDeleteByDistance, 0x18);

}  // namespace uking::ai
