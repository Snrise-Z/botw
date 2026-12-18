#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message telling the linked actors that a boss woke up (0x0800007e).
class MessageReceiverBossAwake : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverBossAwake() override = default;

    bool receive(const ksys::Message& message) override {
        if (message.getType().value != cMessageType)
            return false;

        mReceived = true;
        mSource = message.getSource();
        return true;
    }
    void resetPayload() override {}

private:
    static constexpr u32 cMessageType = 0x0800007e;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverBossAwake, 0x38);

}  // namespace uking::ai
