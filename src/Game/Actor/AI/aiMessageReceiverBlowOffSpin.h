#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "blow off spin" message (0x08000021). Its payload is protected by a spin lock
/// and carries a 3D vector, a float and a bool, all of which are copied into this receiver.
class MessageReceiverBlowOffSpin : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBlowOffSpin() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ sead::Vector3f mVec;
        /* 0x0c */ f32 mValue;
        /* 0x10 */ bool mFlag;
        /* 0x14 */ uking::act::SpinLock mLock;
    };
    KSYS_CHECK_SIZE_NX150(Payload, 0x18);

    /* 0x34 */ sead::Vector3f mVec = sead::Vector3f::zero;
    /* 0x40 */ f32 mValue{};
    /* 0x44 */ bool mFlag{};
    /* 0x48 */ uking::act::SpinLock mLock;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBlowOffSpin, 0x50);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed the receiver (e.g. ~GuardianMiniBlownOff), like in the original. The
// translation unit that owns the vtable expands it out of line so the standalone complete-object
// destructor is still emitted.
#ifndef MESSAGE_RECEIVER_BLOW_OFF_SPIN_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverBlowOffSpin::~MessageReceiverBlowOffSpin() = default;
#endif

}  // namespace uking::ai
