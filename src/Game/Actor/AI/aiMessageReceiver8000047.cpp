#include "Game/Actor/AI/aiMessageReceiver8000047.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type received by this class.
static constexpr u32 cMessageType = 0x08000047;

MessageReceiver8000047::~MessageReceiver8000047() = default;

bool MessageReceiver8000047::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mValue = payload->value;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiver8000047::resetPayload() {
    mLock.lock();
    mValue = 0;
    mLock.unlock();
}

}  // namespace uking::ai
