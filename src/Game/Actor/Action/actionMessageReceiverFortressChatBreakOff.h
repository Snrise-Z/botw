#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Receives a message sent by a chat partner.
class MessageReceiverFortressChatBreakOff : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverFortressChatBreakOff() override = default;

    int receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// Clears the received flag and the link to the chat partner.
    void reset() {
        mReceived = false;
        mLink.reset();
    }

    bool isReceived() const { return mReceived; }

    /// The actor the chat partner's message refers to.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;

private:
    static constexpr u32 cMessageType = 0x080000a0;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x48 */ u32 _48{};
};
KSYS_CHECK_SIZE_NX150(MessageReceiverFortressChatBreakOff, 0x50);

inline int MessageReceiverFortressChatBreakOff::receive(const ksys::Message& message) {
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
