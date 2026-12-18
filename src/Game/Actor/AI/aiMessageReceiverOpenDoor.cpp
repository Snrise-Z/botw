#include "Game/Actor/AI/aiMessageReceiverOpenDoor.h"

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by MessageSenderOpenDoor when the linked door actor should open.
static constexpr u32 cMessageType = 0x08000009;

// NON_MATCHING: the original tests bit 0 of AttentionBinder::receive()'s result and falls
// through into the early return path; this build branches to the same return block at the end of
// the function instead (the compiler tested the same bit and returns the same value, the block
// placement differs).
bool MessageReceiverOpenDoor::receive(const ksys::Message& message) {
    if (uking::act::AttentionBinder::receive(message) & 1)
        return true;

    if (message.getType().value != cMessageType)
        return false;

    mLink = *static_cast<ksys::act::BaseProcLink*>(message.getUserData());
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
