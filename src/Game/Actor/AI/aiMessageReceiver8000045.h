#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that an actor sends to a receive-check AI, and remembers the sender.
class MessageReceiver8000045 : public uking::act::MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiver8000045, 0x38);

}  // namespace uking::ai
