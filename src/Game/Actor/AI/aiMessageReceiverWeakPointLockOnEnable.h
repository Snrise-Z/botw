#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that enables locking on to weak points (0x0800002e).
class MessageReceiverWeakPointLockOnEnable : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverWeakPointLockOnEnable() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverWeakPointLockOnEnable, 0x38);

}  // namespace uking::ai
