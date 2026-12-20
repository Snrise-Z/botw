#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Receives a broadcast message from an actor that wants to unregister itself from an AI.
class MessageReceiverBroadCastUnregister : public uking::act::MessageReceiverLink {
public:
    /// Defined in actionDgnObjDlcGondolaCreateTag.cpp so that the create tag can inline it.
    ~MessageReceiverBroadCastUnregister() override;

    bool receive(const ksys::Message& message) override {
        if (message.getType().value != cUnregisterMessageType)
            return false;

        auto* payload = static_cast<Payload*>(message.getUserData());
        if (!payload)
            return false;

        auto& link = mPayload.link;
        payload->lock.lock();
        link = payload->link;
        payload->lock.unlock();

        mReceived = true;
        mSource = message.getSource();
        return true;
    }

    void resetPayload() override {}

    /// The actor that was named by the last received message, together with the lock that
    /// protects it.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x38 */ Payload mPayload;

private:
    // TODO: give this message type a proper name once its sender is decompiled.
    static constexpr u32 cUnregisterMessageType = 0x08000041;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBroadCastUnregister, 0x50);

}  // namespace uking::action
