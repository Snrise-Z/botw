#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Tells a boss battle room to rotate by the given rotation and to run the given command.
class MessageSenderBossBattleRoomRotate : public act::MessageSender {
public:
    explicit MessageSenderBossBattleRoomRotate(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

    struct Rotation {
        /* 0x00 */ u32 x = 0;
        /* 0x04 */ u32 y = 0;
    };

    struct Payload {
        /* 0x00 */ Rotation rotation;
        /* 0x08 */ u32 command = 0;
        /* 0x0c */ u8 flag = 0;
        /* 0x10 */ uking::act::SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;

private:
    static constexpr u32 cMessageType = 0x080000d7;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBossBattleRoomRotate, 0x30);

}  // namespace uking::ai
