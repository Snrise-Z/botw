#include "Game/Actor/AI/aiMessageReceiverDetonateBomb.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverDetonateBomb::~MessageReceiverDetonateBomb() = default;

// Message type sent by RuneMgr to a remote bomb that should be detonated.
static constexpr u32 cMessageType = 0x0800000a;

int MessageReceiverDetonateBomb::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
