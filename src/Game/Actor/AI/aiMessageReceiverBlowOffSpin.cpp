#define MESSAGE_RECEIVER_BLOW_OFF_SPIN_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/AI/aiMessageReceiverBlowOffSpin.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverBlowOffSpin::~MessageReceiverBlowOffSpin() = default;

// Blow off spin message type.
static constexpr u32 cMessageType = 0x08000021;

bool MessageReceiverBlowOffSpin::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mVec = payload->mVec;
    mValue = payload->mValue;
    mFlag = payload->mFlag;
    payload->mLock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverBlowOffSpin::resetPayload() {
    mLock.lock();
    mVec = sead::Vector3f::zero;
    mValue = 0;
    mFlag = false;
    mLock.unlock();
}

}  // namespace uking::ai
