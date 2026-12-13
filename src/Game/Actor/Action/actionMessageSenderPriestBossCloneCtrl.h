#pragma once

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::action {

class PriestBossClonesSpawn;

/// Sends the message that tells the recipient which actor is the clone's linked target.
class MessageSenderPriestBossCloneCtrl : public act::MessageSender {
public:
    explicit MessageSenderPriestBossCloneCtrl(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}
    ~MessageSenderPriestBossCloneCtrl() override = default;

    void* getUserData() override { return &mPayload; }

private:
    friend class PriestBossClonesSpawn;

    static constexpr u32 cMessageType = 0x080000d5;

    /// The data that is attached to outgoing messages. The receiver copies it into its own
    /// state while holding the lock.
    struct Payload {
        /* 0x00 */ u32 _0 = 0;
        /* 0x08 */ ksys::act::BaseProcLink link;
        /* 0x18 */ u8 _18 = 0;
        /* 0x1c */ act::SpinLock lock;
    };

    // 0x18
    Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderPriestBossCloneCtrl, 0x38);

}  // namespace uking::action
