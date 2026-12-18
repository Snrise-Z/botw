#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that tells this actor to drop the necklace part it is holding, and
/// remembers which actor the message refers to.
class MessageReceiverDropNecklacePart : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverDropNecklacePart() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// The actor the message refers to.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDropNecklacePart, 0x48);

}  // namespace uking::ai
