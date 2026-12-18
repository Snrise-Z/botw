#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that disables locking on to weak points (0x0800002d).
class MessageReceiverWeakPointLockOnDisable : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverWeakPointLockOnDisable() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverWeakPointLockOnDisable, 0x38);

}  // namespace uking::ai
