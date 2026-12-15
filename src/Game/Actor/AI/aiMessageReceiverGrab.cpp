#include "Game/Actor/AI/aiMessageReceiverGrab.h"

#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent to an actor to notify it that it is being grabbed.
static constexpr u32 cMessageType = 0x08000001;

// NON_MATCHING: the result of AttentionBinder::receive() is compared against zero instead of being
// tested as a boolean (the receiver base class declares receive() as returning int); the branch
// behaves identically because receive() only ever returns 0 or 1.
int MessageReceiverGrab::receive(const ksys::Message& message) {
    if (AttentionBinder::receive(message))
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
