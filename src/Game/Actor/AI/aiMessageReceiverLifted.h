#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Receives the "lifted" message (0x05800000) sent by MessageSenderLifted. The payload is the
/// link of the actor that was lifted, protected by a spin lock.
class MessageReceiverLifted : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverLifted() override = default;

    // NON_MATCHING: the destination address for the link copy is materialised after the spin
    // lock's acquire loop instead of before it (pure instruction scheduling difference).
    int receive(const ksys::Message& message) override {
        if (message.getType().value != cMessageType)
            return false;

        auto* payload = static_cast<Payload*>(message.getUserData());
        if (!payload)
            return false;

        payload->lock.lock();
        mTargetLink = payload->link;
        payload->lock.unlock();

        mReceived = true;
        mSource = message.getSource();
        return true;
    }

    void resetPayload() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /// Link to the actor that was lifted.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
    // The constructors of the AIs that embed this receiver zero-initialise these four bytes, but
    // no code in the binary ever reads or writes them: their purpose is not known.
    /* 0x48 */ u32 _48{};

private:
    /// Message type sent by MessageSenderLifted.
    static constexpr u32 cMessageType = 0x05800000;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverLifted, 0x50);

}  // namespace uking::ai
