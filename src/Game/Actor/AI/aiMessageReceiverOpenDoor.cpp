#include "Game/Actor/AI/aiMessageReceiverOpenDoor.h"

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by MessageSenderOpenDoor when the linked door actor should open.
static constexpr u32 cMessageType = 0x08000009;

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
