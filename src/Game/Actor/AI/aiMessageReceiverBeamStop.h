#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message asking the actor to stop a beam (0x08000039).
class MessageReceiverBeamStop : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBeamStop() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBeamStop, 0x38);

}  // namespace uking::ai
