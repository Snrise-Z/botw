#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "next" message (0x080000a6) that tells SeqNextMessage to advance, and remembers
/// the sender of the message.
class MessageReceiverSeqNext : public uking::act::MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverSeqNext, 0x38);

}  // namespace uking::ai
