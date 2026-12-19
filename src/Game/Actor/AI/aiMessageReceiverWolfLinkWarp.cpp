#include "Game/Actor/AI/aiMessageReceiverWolfLinkWarp.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Wolf-link warp message type.
static constexpr u32 cMessageType = 0x080000a8;

MessageReceiverWolfLinkWarp::~MessageReceiverWolfLinkWarp() = default;

bool MessageReceiverWolfLinkWarp::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    mWarpType = payload->warpType;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
