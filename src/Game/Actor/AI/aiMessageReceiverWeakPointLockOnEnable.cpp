#include "Game/Actor/AI/aiMessageReceiverWeakPointLockOnEnable.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Weak point lock-on enable message type.
static constexpr u32 cMessageType = 0x0800002e;

MessageReceiverWeakPointLockOnEnable::~MessageReceiverWeakPointLockOnEnable() = default;

bool MessageReceiverWeakPointLockOnEnable::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverWeakPointLockOnEnable::resetPayload() {}

}  // namespace uking::ai
