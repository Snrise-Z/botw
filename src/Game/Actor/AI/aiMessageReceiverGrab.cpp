#include "Game/Actor/AI/aiMessageReceiverGrab.h"

#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent to an actor to notify it that it is being grabbed.
static constexpr u32 cMessageType = 0x08000001;

// NON_MATCHING: the original tests bit 0 of AttentionBinder::receive()'s result and falls through
// into the early return path; this build branches to the same return block at the end of the
// function instead (the compiler tested the same bit and returns the same value, the block
// placement differs).
bool MessageReceiverGrab::receive(const ksys::Message& message) {
    if (AttentionBinder::receive(message) & 1)
        return true;

    if (message.getType().value != cMessageType)
        return false;

    auto* proc = static_cast<ksys::act::BaseProc*>(message.getUserData());
    mLink.acquire(proc, false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
