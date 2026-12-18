#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the caution message (0x080000c0), which carries the position the linked actor
/// should be cautious about.
class MessageReceiverCautionAtPos : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverCautionAtPos() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ sead::Vector3f pos;
        /* 0x0c */ uking::act::SpinLock lock;
    };

    /* 0x34 */ sead::Vector3f mPos;

private:
    static constexpr u32 cMessageType = 0x080000c0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverCautionAtPos, 0x40);

}  // namespace uking::ai
