#include "Game/Actor/System/actMessageReceiverAttackHadNoEffect.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message type a proper name once the sender is decompiled.
static constexpr u32 cMessageType = 0x0800006e;

MessageReceiverAttackHadNoEffect::~MessageReceiverAttackHadNoEffect() = default;

// NON_MATCHING: the destination address for the link copy is computed after the spin lock's
// acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverAttackHadNoEffect::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mTargetLink = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverAttackHadNoEffect::resetPayload() {}

}  // namespace uking::act
