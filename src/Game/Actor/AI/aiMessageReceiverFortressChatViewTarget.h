#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Receives the fortress chat view target message, which asks this actor to look at the linked
/// actor.
class MessageReceiverFortressChatViewTarget : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverFortressChatViewTarget() override = default;

    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// Clears the received flag and the receiver's link.
    void reset() {
        mReceived = false;
        mLink.reset();
    }

    bool isReceived() const { return mReceived; }

    /// The actor the message referred to, together with the lock that protects it.
    /* 0x38 */ uking::act::LockedProcLink mTargetLink;

private:
    static constexpr u32 cMessageType = 0x080000a2;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverFortressChatViewTarget, 0x50);

}  // namespace uking::ai
