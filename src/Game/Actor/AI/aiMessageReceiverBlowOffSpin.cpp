#include "Game/Actor/AI/aiMessageReceiverBlowOffSpin.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by uking::ai::GuardianMiniRoot::MessageSender.
static constexpr u32 cMessageType = 0x08000021;

MessageReceiverBlowOffSpin::~MessageReceiverBlowOffSpin() = default;

int MessageReceiverBlowOffSpin::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mSpinVec = payload->mSpinVec;
    mSpinValue = payload->mSpinValue;
    mIsSpinEnd = payload->mIsSpinEnd;
    payload->mLock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverBlowOffSpin::resetPayload() {
    mLock.lock();
    mSpinVec = sead::Vector3f::zero;
    mSpinValue = 0;
    mIsSpinEnd = false;
    mLock.unlock();
}

}  // namespace uking::ai
