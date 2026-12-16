#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "blown off spin" message (0x08000021) that the guardian minis send to each
/// other when one of them is knocked away by a rolling attack. The payload carries the spin
/// vector, a signed spin value and whether the spin has ended.
class MessageReceiverBlowOffSpin : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBlowOffSpin() override;

    int receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ sead::Vector3f mSpinVec;
        /* 0x0c */ f32 mSpinValue;
        /* 0x10 */ bool mIsSpinEnd;
        /* 0x14 */ uking::act::SpinLock mLock;
    };
    KSYS_CHECK_SIZE_NX150(Payload, 0x18);

    /* 0x34 */ sead::Vector3f mSpinVec = sead::Vector3f::zero;
    /* 0x40 */ f32 mSpinValue{};
    /* 0x44 */ bool mIsSpinEnd{};
    /* 0x48 */ uking::act::SpinLock mLock;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBlowOffSpin, 0x50);

}  // namespace uking::ai
