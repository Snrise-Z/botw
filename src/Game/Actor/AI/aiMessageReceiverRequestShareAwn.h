#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "request share awn" message (0x080000bf) sent by the actor that wants to share.
class MessageReceiverRequestShareAwn : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverRequestShareAwn() override;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// Link to the actor that requested the sharing, together with the lock that protects it.
    /* 0x38 */ uking::act::LockedProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverRequestShareAwn, 0x50);

}  // namespace uking::ai
