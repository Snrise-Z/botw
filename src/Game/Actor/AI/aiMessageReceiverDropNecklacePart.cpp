#include "Game/Actor/AI/aiMessageReceiverDropNecklacePart.h"

#include "Game/Actor/System/actLockedProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by uking::ai::MessageSenderDropNecklacePart.
static constexpr u32 cMessageType = 0x080000ab;

MessageReceiverDropNecklacePart::~MessageReceiverDropNecklacePart() = default;

int MessageReceiverDropNecklacePart::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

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

void MessageReceiverDropNecklacePart::resetPayload() {}

}  // namespace uking::ai
