#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverBossBattleRoomRotate : public MessageReceiverLink {
public:
    ~MessageReceiverBossBattleRoomRotate() override = default;
    bool receive(const ksys::Message& message) override;

    /// The command of the last message copied into the payload.
    u32 getCommand() const { return mCommand; }

    // The first two fields of the payload form an 8-byte value that is always copied as a
    // whole; keep them grouped so that the compiler can do that with a single access.
    struct Rotation {
        /* 0x00 */ f32 x = 0;
        /* 0x04 */ f32 y = 0;
    };

    /// The rotation of the last message copied into the payload.
    const Rotation& getRotation() const { return mRotation; }

private:
    struct Payload {
        /* 0x00 */ Rotation rotation;
        /* 0x08 */ u32 command = 0;
        /* 0x0c */ u8 flag = 0;
        /* 0x10 */ SpinLock lock;
    };

    /* 0x34 */ Rotation mRotation;
    /* 0x3c */ u32 mCommand = 0;
    /* 0x40 */ u8 mFlag = 0;
    /// Only the sender's lock is used; this slot mirrors it and is never touched by the receiver.
    /* 0x44 */ SpinLock mLock;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBossBattleRoomRotate, 0x48);

}  // namespace uking::act
