#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Receives a message sent by a chat partner.
class MessageReceiverFortressChatBreakOff : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverFortressChatBreakOff() override = default;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// Clears the received flag and the link to the chat partner.
    void reset() {
        mReceived = false;
        mLink.reset();
    }

    bool isReceived() const { return mReceived; }

    /// The actor the chat partner's message refers to, together with the lock that protects it.
    /* 0x38 */ uking::act::LockedProcLink mTargetLink;

private:
    static constexpr u32 cMessageType = 0x080000a0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverFortressChatBreakOff, 0x50);

inline bool MessageReceiverFortressChatBreakOff::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<uking::act::LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    auto& link = mTargetLink.mLink;
    payload->mLock.lock();
    link = payload->mLink;
    payload->mLock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::action
