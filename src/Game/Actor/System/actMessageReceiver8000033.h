#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Receives message type 0x08000033, whose only payload is the message source.
class MessageReceiver8000033 : public MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiver8000033, 0x38);

}  // namespace uking::act
