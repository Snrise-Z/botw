#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives message type 0x08000047, whose payload carries a value guarded by a lock.
class MessageReceiver8000047 : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiver8000047() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    struct Payload {
        /* 0x00 */ u32 value;
        /* 0x04 */ uking::act::SpinLock lock;
    };

    /* 0x34 */ u32 mValue{};
    /* 0x38 */ uking::act::SpinLock mLock;
};
KSYS_CHECK_SIZE_NX150(MessageReceiver8000047, 0x40);

}  // namespace uking::ai
