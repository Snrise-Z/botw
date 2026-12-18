#include "Game/Actor/AI/aiMessageReceiverTrapActivateOrder.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Trap activate order message type.
static constexpr u32 cMessageType = 0x08000029;

// NON_MATCHING: the second link reset address is recomputed instead of one being kept in a
// register (pure register allocation difference).
MessageReceiverTrapActivateOrder::~MessageReceiverTrapActivateOrder() = default;

// NON_MATCHING: the destination address for the first link copy is materialised after the spin
// lock's acquire loop, and the source and destination of the second copy are materialised in the
// opposite order (pure instruction scheduling differences).
bool MessageReceiverTrapActivateOrder::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mTargetLink = payload->targetLink;
    mCommanderLink = payload->commanderLink;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
