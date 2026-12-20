#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverEnemyNotice : public MessageReceiverLink {
public:
    ~MessageReceiverEnemyNotice() override;
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink targetLink;
        /* 0x10 */ ksys::act::BaseProcLink senderLink;
        /* 0x20 */ u32 value;
        /* 0x24 */ u32 command;
        /* 0x28 */ sead::Vector3f targetPos;
        /* 0x34 */ u8 flag;
        /* 0x38 */ SpinLock lock;
    };

    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
    /* 0x48 */ ksys::act::BaseProcLink mSenderLink;
    /* 0x58 */ u32 mValue{0x7fffffff};
    /* 0x5c */ u32 mCommand{};
    /* 0x60 */ sead::Vector3f mTargetPos{sead::Vector3f::zero};
    /* 0x6c */ u8 mFlag{};
};
KSYS_CHECK_SIZE_NX150(MessageReceiverEnemyNotice, 0x70);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed the receiver, like in the original. The translation unit that owns the vtable
// expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_RECEIVER_ENEMY_NOTICE_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverEnemyNotice::~MessageReceiverEnemyNotice() = default;
#endif

}  // namespace uking::act
