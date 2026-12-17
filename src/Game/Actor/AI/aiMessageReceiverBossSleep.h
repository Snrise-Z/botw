#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message telling the linked actors that a boss is asleep (0x0800007d).
class MessageReceiverBossSleep : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBossSleep() override = default;

    int receive(const ksys::Message& message) override;
    void resetPayload() override;

private:
    static constexpr u32 cMessageType = 0x0800007d;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBossSleep, 0x38);

}  // namespace uking::ai
