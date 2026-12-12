#include "Game/Actor/System/actMessageReceiverBossBattleRoomRotate.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message type a proper name once the sender is decompiled.
static constexpr u32 cMessageType = 0x080000d7;

MessageReceiverBossBattleRoomRotate::~MessageReceiverBossBattleRoomRotate() = default;

int MessageReceiverBossBattleRoomRotate::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());

    payload->lock.lock();
    mRotation = payload->rotation;
    mCommand = payload->command;
    mFlag = payload->flag;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
