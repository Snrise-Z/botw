#include "Game/Actor/AI/aiMessageReceiverPullOutTreeRequest.h"

#include "Game/Actor/System/actLockedProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// "Pull out tree request" message type, sent by MessageSenderPullOutTreeRequest.
static constexpr u32 cMessageType = 0x08000018;

MessageReceiverPullOutTreeRequest::~MessageReceiverPullOutTreeRequest() = default;

bool MessageReceiverPullOutTreeRequest::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<act::LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mRequesterLink;
    payload->mLock.lock();
    link = payload->mLink;
    payload->mLock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverPullOutTreeRequest::resetPayload() {}

}  // namespace uking::ai
