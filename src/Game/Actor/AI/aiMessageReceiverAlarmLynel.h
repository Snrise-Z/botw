#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the alarm message (0x080000ac) sent by MessageSenderAlarmLynel.
class MessageReceiverAlarmLynel : public uking::act::MessageReceiverLink {
public:
    /// Alarm message type sent by MessageSenderAlarmLynel.
    static constexpr u32 cMessageType = 0x080000ac;

    ~MessageReceiverAlarmLynel() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ s32 value;
        /* 0x04 */ uking::act::SpinLock lock;
    };

    /* 0x34 */ s32 mValue;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverAlarmLynel, 0x38);

}  // namespace uking::ai
