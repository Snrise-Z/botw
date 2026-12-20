#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the target notice message (0x08000007) sent by MessageSenderTargetNotice.
/// The payload is the target's proc link, protected by a spin lock.
class MessageReceiverTargetNotice : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverTargetNotice() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /// Link to the actor the sender noticed.
    ksys::act::BaseProcLink& getTargetLink() { return mTargetLink; }
    const ksys::act::BaseProcLink& getTargetLink() const { return mTargetLink; }

private:
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverTargetNotice, 0x48);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed the receiver (e.g. ~PreyNormal), like in the original. The translation unit
// that owns the vtable expands it out of line so the standalone complete-object destructor is
// still emitted.
#ifndef MESSAGE_RECEIVER_TARGET_NOTICE_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverTargetNotice::~MessageReceiverTargetNotice() = default;
#endif

}  // namespace uking::ai
