#define MESSAGE_RECEIVER_PRIEST_BOSS_CLONE_CTRL_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/System/actMessageReceiverPriestBossCloneCtrl.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

MessageReceiverPriestBossCloneCtrl::~MessageReceiverPriestBossCloneCtrl() = default;

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000d5;

bool MessageReceiverPriestBossCloneCtrl::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mCommand = payload->command;
    mIsDone = payload->isDone;
    auto& link = mTargetLink;
    link = payload->link;
    payload->lock.unlock();

    mLink = payload->link;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
