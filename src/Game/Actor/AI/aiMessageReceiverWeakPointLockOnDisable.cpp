#include "Game/Actor/AI/aiMessageReceiverWeakPointLockOnDisable.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Weak point lock-on disable message type.
static constexpr u32 cMessageType = 0x0800002d;

MessageReceiverWeakPointLockOnDisable::~MessageReceiverWeakPointLockOnDisable() = default;

bool MessageReceiverWeakPointLockOnDisable::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverWeakPointLockOnDisable::resetPayload() {}

}  // namespace uking::ai
