#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking {

class MessageSenderDetonateSwallowedBomb : public act::MessageSender {
public:
    explicit MessageSenderDetonateSwallowedBomb(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, 0x8000042) {}
    ~MessageSenderDetonateSwallowedBomb() override = default;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    ksys::act::BaseProcLink mProcLink;
};
KSYS_CHECK_SIZE_NX150(MessageSenderDetonateSwallowedBomb, 0x28);

}  // namespace uking
