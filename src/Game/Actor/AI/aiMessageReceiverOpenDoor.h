#pragma once

#include "Game/Actor/System/actAttentionBinder.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the messages that open a door: the player "Open" attention message and the
/// MessageSenderOpenDoor message sent by the actor the door is linked to.
class MessageReceiverOpenDoor : public uking::act::AttentionBinder {
public:
    /// The door can only be opened through the "Open" attention action.
    MessageReceiverOpenDoor() : AttentionBinder(ksys::act::AttActionCode::Open) {}

    bool receive(const ksys::Message& message) override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverOpenDoor, 0x40);

}  // namespace uking::ai
