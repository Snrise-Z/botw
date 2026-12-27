#include "Game/Actor/AI/aiMessageReceiverNestSwarmMaybe.h"

#include "Game/Actor/AI/aiBeeSwarmNormal.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Nest swarm message type.
static constexpr u32 cMessageType = 0x08000010;

MessageReceiverNestSwarmMaybe::~MessageReceiverNestSwarmMaybe() = default;

// The nest message owns the target and sender links for the lifetime of the swarm's normal AI.
BeeSwarmNormal::~BeeSwarmNormal() = default;

bool BeeSwarmNormal::handleMessage_(const ksys::Message& message) {
    const bool received = mNestMessage.mReceived;
    if (!mNestMessage.receive(message))
        return EnemyNormal::handleMessage_(message);

    mTerritoryCenterPos = mNestMessage.mPayload.mSenderPos;
    if (!received)
        setEnemyTarget(mActor, &mNestMessage.mPayload.mTargetLink, nullptr, nullptr);
    return true;
}

// NON_MATCHING: the destination address for the first link copy is materialised after the spin
// lock's acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverNestSwarmMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mPayload.mTargetLink = payload->mTargetLink;
    mPayload.mSenderLink = payload->mSenderLink;
    mPayload.mTargetPos = payload->mTargetPos;
    mPayload.mSenderPos = payload->mSenderPos;
    payload->mLock.unlock();

    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(payload->mSenderLink.getProc(nullptr, nullptr));
    mLink.acquire(actor, false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
