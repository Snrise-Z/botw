#include "Game/Actor/Action/actionMessageReceiverCreateAtMtx.h"

#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// Same message type as MessageSenderCreateAtMtx.
static constexpr u32 cCreateAtMtxMessageType = 0x0800005d;

MessageReceiverCreateAtMtx::~MessageReceiverCreateAtMtx() = default;

int MessageReceiverCreateAtMtx::receive(const ksys::Message& message) {
    if (message.getType().value != cCreateAtMtxMessageType)
        return false;

    auto* payload = static_cast<MessageSenderCreateAtMtx::Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mRestDistTime = payload->mRestDistTime;
    mMatrix = payload->mMatrix;
    payload->mLock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::action
