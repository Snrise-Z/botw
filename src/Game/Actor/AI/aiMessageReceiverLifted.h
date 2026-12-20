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
    ~MessageReceiverLifted() override;

    // NON_MATCHING: the destination address for the link copy is materialised after the spin
    // lock's acquire loop instead of before it (pure instruction scheduling difference).
    bool receive(const ksys::Message& message) override {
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

private:
    /// Message type sent by MessageSenderLifted.
    static constexpr u32 cMessageType = 0x05800000;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverLifted, 0x48);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed the receiver (e.g. ~Lifted), like in the original. The translation unit that
// owns the vtable expands it out of line so the standalone complete-object destructor is emitted.
#ifndef MESSAGE_RECEIVER_LIFTED_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverLifted::~MessageReceiverLifted() = default;
#endif

}  // namespace uking::ai
