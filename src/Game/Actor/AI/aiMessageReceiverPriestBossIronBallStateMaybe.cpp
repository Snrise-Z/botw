#include "Game/Actor/AI/aiMessageReceiverPriestBossIronBallStateMaybe.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// "Iron ball state" message type, sent by MessageSenderPriestBossIronBallStateMaybe.
static constexpr u32 cMessageType = 0x080000de;

MessageReceiverPriestBossIronBallStateMaybe::~MessageReceiverPriestBossIronBallStateMaybe() =
    default;

bool MessageReceiverPriestBossIronBallStateMaybe::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    copyIronBallStateUnderSpinLock(*payload, mPayload);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
