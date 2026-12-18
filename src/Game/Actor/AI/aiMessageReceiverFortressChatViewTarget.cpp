#include "Game/Actor/AI/aiMessageReceiverFortressChatViewTarget.h"

namespace uking::ai {

bool MessageReceiverFortressChatViewTarget::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<uking::act::LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mTargetLink.mLink;
    payload->mLock.lock();
    link = payload->mLink;
    payload->mLock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverFortressChatViewTarget::resetPayload() {}

}  // namespace uking::ai
