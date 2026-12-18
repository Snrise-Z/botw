#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "call cancel" message (0x08000008). The payload is the proc link of the actor
/// that sent it.
class MessageReceiverCallCancelMaybe : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverCallCancelMaybe() override = default;

    bool receive(const ksys::Message& message) override;

    /* 0x38 */ ksys::act::BaseProcLink mSenderLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverCallCancelMaybe, 0x48);

}  // namespace uking::ai
