#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "stop order" message (0x08000046) and remembers that it was received.
class MessageReceiverStopOrderMaybe : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverStopOrderMaybe() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverStopOrderMaybe, 0x38);

}  // namespace uking::ai
