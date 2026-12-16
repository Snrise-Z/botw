#include "Game/Actor/AI/aiMessageReceiverBallOperateMaybe.h"

#include "Game/Actor/Action/actionMessageSenderBallOperateMaybe.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by uking::action::MessageSenderBallOperateMaybe.
static constexpr u32 cMessageType = 0x08000037;

// NON_MATCHING: the address of mSenderLink is recomputed instead of being kept in a saved
// register.
MessageReceiverBallOperateMaybe::~MessageReceiverBallOperateMaybe() = default;

// NON_MATCHING: the address of mSenderLink is materialised after instead of before the spin
// lock's acquire loop, and the two copy destinations are materialised in the opposite order; the
// calls and their arguments are identical.
int MessageReceiverBallOperateMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload =
        static_cast<uking::action::MessageSenderBallOperateMaybe::Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mSenderLink = payload->mLink;
    mOwnerLink = payload->mOwnerLink;
    mBallPos = payload->mBallPos;
    mWaitTime = payload->mWaitTime;
    mCommand = payload->mCommand;
    mAngle = payload->mAngle;
    mCenterPos = payload->mCenterPos;
    mLevel = payload->mLevel;
    payload->mLock.unlock();

    mLink.acquire(sead::DynamicCast<ksys::act::BaseProc>(payload->mLink.getProc(nullptr, nullptr)),
                  false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
