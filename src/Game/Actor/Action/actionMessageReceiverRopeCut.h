#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Receives a notification that a rope has been cut.
class MessageReceiverRopeCut : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverRopeCut() override = default;

    bool receive(const ksys::Message& message) override {
        if (message.getType().value != cMessageType)
            return false;

        mReceived = true;
        mSource = message.getSource();
        return true;
    }

    void resetPayload() override;

    /// Clears the received flag and the payload that was copied from the message.
    void reset() {
        mReceived = false;
        mLink.reset();
        resetPayload();
    }

    bool isReceived() const { return mReceived; }

private:
    static constexpr u32 cMessageType = 0x0800002a;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverRopeCut, 0x38);

}  // namespace uking::action
