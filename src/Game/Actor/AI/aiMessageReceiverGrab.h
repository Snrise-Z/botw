#pragma once

#include "Game/Actor/System/actAttentionBinder.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the player's "Grab" attention message and the message sent by the actor that grabs
/// this actor.
class MessageReceiverGrab : public uking::act::AttentionBinder {
public:
    MessageReceiverGrab() : AttentionBinder(ksys::act::AttActionCode::Grab) {}

    bool receive(const ksys::Message& message) override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverGrab, 0x40);

}  // namespace uking::ai
