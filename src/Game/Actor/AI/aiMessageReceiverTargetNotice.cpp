#define MESSAGE_RECEIVER_TARGET_NOTICE_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/AI/aiMessageReceiverTargetNotice.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

MessageReceiverTargetNotice::~MessageReceiverTargetNotice() = default;

// Target notice message type.
static constexpr u32 cMessageType = 0x08000007;

// NON_MATCHING: the destination address for the link copy is materialised after the spin lock's
// acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverTargetNotice::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mTargetLink = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverTargetNotice::resetPayload() {}

}  // namespace uking::ai
