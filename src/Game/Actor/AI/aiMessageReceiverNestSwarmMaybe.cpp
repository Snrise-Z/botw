#include "Game/Actor/AI/aiMessageReceiverNestSwarmMaybe.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Nest swarm message type.
static constexpr u32 cMessageType = 0x08000010;

// NON_MATCHING: the second link reset address is recomputed instead of one being kept in a
// register (pure register allocation difference).
MessageReceiverNestSwarmMaybe::~MessageReceiverNestSwarmMaybe() = default;

// NON_MATCHING: the destination address for the first link copy is materialised after the spin
// lock's acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverNestSwarmMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mTargetLink = payload->mTargetLink;
    mSenderLink = payload->mSenderLink;
    mTargetPos = payload->mTargetPos;
    mSenderPos = payload->mSenderPos;
    payload->mLock.unlock();

    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(payload->mSenderLink.getProc(nullptr, nullptr));
    mLink.acquire(actor, false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
