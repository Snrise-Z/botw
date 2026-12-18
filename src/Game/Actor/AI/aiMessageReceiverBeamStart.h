#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message asking the actor to start a beam (0x08000038).
class MessageReceiverBeamStart : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBeamStart() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBeamStart, 0x38);

}  // namespace uking::ai
