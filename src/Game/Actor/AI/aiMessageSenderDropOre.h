#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Tells the Golem weak point to drop the ore it is holding.
class MessageSenderDropOre : public act::MessageSender {
public:
    explicit MessageSenderDropOre(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x080000aa;
};
KSYS_CHECK_SIZE_NX150(MessageSenderDropOre, 0x18);

}  // namespace uking::ai
