#include "Game/Actor/System/actMessageReceiverPriestBossIronBallCtrl.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000da;

MessageReceiverPriestBossIronBallCtrl::~MessageReceiverPriestBossIronBallCtrl() = default;

int MessageReceiverPriestBossIronBallCtrl::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    _38 = payload->_0;
    _3c = payload->_4;
    _40 = payload->_8;
    _44 = payload->_c;
    _4c = payload->_14;
    auto& link = mTargetLink;
    link = payload->link;
    payload->lock.unlock();

    mLink = payload->link;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
