#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the demo-call message (0x08000044), which carries the proc link of the actor this
/// actor should link itself to.
class MessageReceiverDemoCall : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverDemoCall() override = default;

    bool receive(const ksys::Message& message) override;

private:
    static constexpr u32 cMessageType = 0x08000044;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDemoCall, 0x38);

}  // namespace uking::ai
