#include "Game/Actor/AI/aiMessageReceiverRequestShareAwn.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Request share awn message type.
static constexpr u32 cMessageType = 0x080000bf;

MessageReceiverRequestShareAwn::~MessageReceiverRequestShareAwn() = default;

bool MessageReceiverRequestShareAwn::receive(const ksys::Message& message) {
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

void MessageReceiverRequestShareAwn::resetPayload() {}

}  // namespace uking::ai
