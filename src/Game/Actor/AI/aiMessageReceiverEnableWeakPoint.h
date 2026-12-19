#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that a linked actor's weak point is exposed, and remembers the sender.
class MessageReceiverEnableWeakPoint : public uking::act::MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverEnableWeakPoint, 0x38);

}  // namespace uking::ai
