#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that an actor sends to a Golem weak point when it drops an ore, and
/// remembers the sender.
class MessageReceiverDropOre : public uking::act::MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDropOre, 0x38);

}  // namespace uking::ai
