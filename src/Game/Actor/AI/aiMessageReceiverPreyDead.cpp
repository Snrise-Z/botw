#include "Game/Actor/AI/aiMessageReceiverPreyDead.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// "Prey dead" message type, sent by MessageSenderPreyDead.
static constexpr u32 cMessageType = 0x080000a4;

bool MessageReceiverPreyDead::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    // The copy's link is written into the base link once the whole payload has been read.
    auto& payloadLink = mPayload.mLink;
    payload->mLock.lock();
    payloadLink = payload->mLink;
    mPayload.mPreyPos.set(payload->mPreyPos);
    mPayload.mTargetPos.set(payload->mTargetPos);
    payload->mLock.unlock();

    mLink = payloadLink;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
