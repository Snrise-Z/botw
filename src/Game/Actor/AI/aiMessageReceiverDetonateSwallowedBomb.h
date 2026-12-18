#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that detonates the bomb an Octarock swallowed, and remembers which
/// actor (the bomb) the message refers to.
class MessageReceiverDetonateSwallowedBomb : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverDetonateSwallowedBomb() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// The actor the message refers to, i.e. the swallowed bomb.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDetonateSwallowedBomb, 0x48);

}  // namespace uking::ai
