#define MESSAGE_RECEIVER_PRIEST_BOSS_IRON_BALL_CTRL_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/System/actMessageReceiverPriestBossIronBallCtrl.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

MessageReceiverPriestBossIronBallCtrl::~MessageReceiverPriestBossIronBallCtrl() = default;

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000da;

bool MessageReceiverPriestBossIronBallCtrl::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mCommand = payload->command;
    mPos = payload->pos;
    mWaitThunderTime = payload->waitThunderTime;
    auto& link = mTargetLink;
    link = payload->link;
    payload->lock.unlock();

    mLink = payload->link;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
