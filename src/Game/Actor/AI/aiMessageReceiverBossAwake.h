#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message telling the linked actors that a boss woke up (0x0800007e).
class MessageReceiverBossAwake : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBossAwake() override = default;

    int receive(const ksys::Message& message) override;
    void resetPayload() override;

private:
    static constexpr u32 cMessageType = 0x0800007e;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBossAwake, 0x38);

}  // namespace uking::ai
