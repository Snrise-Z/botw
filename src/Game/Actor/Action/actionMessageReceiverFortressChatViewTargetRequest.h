#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Receives a request from another actor to look at a chat target.
class MessageReceiverFortressChatViewTargetRequest : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverFortressChatViewTargetRequest() override = default;

    int receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// Clears the received flag and the link to the requested actor.
    void reset() {
        mReceived = false;
        mLink.reset();
    }

    bool isReceived() const { return mReceived; }

    /// The actor that was requested to be viewed.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;

private:
    static constexpr u32 cMessageType = 0x080000a3;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x48 */ u32 _48{};
};
KSYS_CHECK_SIZE_NX150(MessageReceiverFortressChatViewTargetRequest, 0x50);

inline int MessageReceiverFortressChatViewTargetRequest::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mTargetLink;
    payload->lock.lock();
    link = payload->link;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::action
