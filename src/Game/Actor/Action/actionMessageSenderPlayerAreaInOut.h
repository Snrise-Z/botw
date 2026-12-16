#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking {
class AreaLocationMgr;
class MessageReceiverAreaInOut;
namespace ai {
class CookPotRoot;
}
}  // namespace uking

namespace uking::action {

/// Sends messages that tell the area system whether a player has entered or left an area.
class MessageSenderPlayerAreaInOut : public uking::act::MessageSender {
public:
    explicit MessageSenderPlayerAreaInOut(ksys::act::Actor* actor)
        : MessageSender(&actor->getMessageTransceiver(), cMessageType) {}
    /// Defined inside the class so that it is inlined into the destructors of the classes that
    /// embed the sender, like in the original.
    ~MessageSenderPlayerAreaInOut() override = default;

    void* getUserData() override;

private:
    friend class PlayerAreaInOutSendMessage;
    friend class uking::AreaLocationMgr;
    friend class uking::MessageReceiverAreaInOut;
    friend class uking::ai::CookPotRoot;

    static constexpr u32 cMessageType = 0x08000083;

    /// The actor and the message set the sender was configured with, resolved to the value used
    /// by the receiver. -1 means that no message set was configured.
    struct MessageData {
        s32 messageSet = -1;
        ksys::act::BaseProcLink link;

        /// Defined out of line so the shared copy helper is emitted, like in the original.
        void set(const MessageData& other);
    };

    /// The data that is attached to outgoing messages.
    struct Payload {
        /// Whether the player is entering (true) or leaving (false) the area.
        bool entering = true;
        // 0x08
        MessageData data;
        // 0x20: protects the payload against concurrent access from the message thread.
        uking::act::SpinLock lock;
    };

    // 0x18
    Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPlayerAreaInOut, 0x40);

}  // namespace uking::action
