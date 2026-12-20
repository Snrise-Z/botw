#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Receives message type 0x080000bb, sent when an arrow hits a shield.
class MessageReceiverArrowHitShield : public MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverArrowHitShield, 0x38);

}  // namespace uking::act
