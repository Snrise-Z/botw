#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "pull out tree ready" reply sent by the tree actor.
class MessageReceiverPullOutTreeReady : public act::MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override {}
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPullOutTreeReady, 0x38);

}  // namespace uking::ai
