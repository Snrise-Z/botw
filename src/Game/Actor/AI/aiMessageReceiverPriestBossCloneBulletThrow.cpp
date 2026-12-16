#include "Game/Actor/AI/aiMessageReceiverPriestBossCloneBulletThrow.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// "Clone bullet throw" message type, sent by MessageSenderPriestBossCloneBulletThrow.
static constexpr u32 cMessageType = 0x080000d4;

MessageReceiverPriestBossCloneBulletThrow::~MessageReceiverPriestBossCloneBulletThrow() = default;

// NON_MATCHING: the two address computations passed to the second link copy are emitted in the
// opposite order (pure instruction scheduling difference).
int MessageReceiverPriestBossCloneBulletThrow::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mPayload.mCommand = payload->mCommand;
    mPayload.mCloneLink = payload->mCloneLink;
    mPayload.mBulletLink = payload->mBulletLink;
    mPayload.mPos = payload->mPos;
    mPayload.mReserved = payload->mReserved;
    payload->mLock.unlock();

    mLink = payload->mCloneLink;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
