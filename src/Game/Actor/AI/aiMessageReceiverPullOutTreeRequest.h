#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "pull out tree" request (0x08000018) sent by the actor that wants the tree to be
/// pulled out.
class MessageReceiverPullOutTreeRequest : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverPullOutTreeRequest() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

private:
    /// Link to the actor that requested the tree to be pulled out.
    /* 0x38 */ ksys::act::BaseProcLink mRequesterLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPullOutTreeRequest, 0x48);

}  // namespace uking::ai
