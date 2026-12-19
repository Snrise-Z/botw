#include "Game/Actor/System/actMessageReceiverPriestBossBananaMode.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000d8;

MessageReceiverPriestBossBananaMode::~MessageReceiverPriestBossBananaMode() = default;

bool MessageReceiverPriestBossBananaMode::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    payload->lock.lock();
    mFlag = payload->flag;
    mCommand = payload->command;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
