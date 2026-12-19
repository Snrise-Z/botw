#include "Game/Actor/AI/aiMessageReceiverDetonateBomb.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by RuneMgr to a remote bomb that should be detonated.
static constexpr u32 cMessageType = 0x0800000a;

// Out-of-line complete object destructor; the receiver's vtable refers to it. The actions that own
// a receiver (AttackGrave, RemoteBomb) define an inline copy of this destructor so that the member
// is destroyed in place, exactly as in the original.
MessageReceiverDetonateBomb::~MessageReceiverDetonateBomb() = default;

bool MessageReceiverDetonateBomb::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
