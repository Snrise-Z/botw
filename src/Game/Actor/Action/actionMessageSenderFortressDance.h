#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Sends a message that makes the recipient start dancing during a fortress chat.
class MessageSenderFortressDance : public act::MessageSender {
public:
    /// Payload shared with the receiving thread: the linked actor and value are only valid while
    /// the lock is held.
    struct Data {
        // 0x00
        ksys::act::BaseProcLink mProcLink;
        // 0x10
        u32 mValue = -1;
        // 0x14
        act::SpinLock mLock;
    };

    explicit MessageSenderFortressDance(ksys::act::Actor& actor)
        : act::MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderFortressDance() override;

    void* getUserData() override { return &mData; }

    // 0x18
    Data mData;

private:
    static constexpr u32 cMessageType = 0x080000a5;
};
KSYS_CHECK_SIZE_NX150(MessageSenderFortressDance, 0x30);

}  // namespace uking::action
