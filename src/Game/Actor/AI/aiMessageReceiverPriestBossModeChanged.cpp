#include "Game/Actor/AI/aiMessageReceiverPriestBossModeChanged.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// "Mode changed" message type, sent by MessageSenderPriestBossModeChanged.
static constexpr u32 cMessageType = 0x080000db;

MessageReceiverPriestBossModeChanged::~MessageReceiverPriestBossModeChanged() = default;

bool MessageReceiverPriestBossModeChanged::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mMode = payload->mMode;
    mTargetLink = payload->mLink;
    payload->mLock.unlock();

    mLink = payload->mLink;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
