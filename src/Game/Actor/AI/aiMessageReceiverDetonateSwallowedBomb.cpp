#include "Game/Actor/AI/aiMessageReceiverDetonateSwallowedBomb.h"

#include "Game/Actor/System/actLockedProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by uking::MessageSenderDetonateSwallowedBomb.
static constexpr u32 cMessageType = 0x08000042;

MessageReceiverDetonateSwallowedBomb::~MessageReceiverDetonateSwallowedBomb() = default;

bool MessageReceiverDetonateSwallowedBomb::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    // The sender's user data points at the bomb's link; the lock that protects it follows the
    // link, so the payload has the same layout as a LockedProcLink.
    auto* payload = static_cast<uking::act::LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mTargetLink;
    payload->mLock.lock();
    link = payload->mLink;
    payload->mLock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverDetonateSwallowedBomb::resetPayload() {}

}  // namespace uking::ai
