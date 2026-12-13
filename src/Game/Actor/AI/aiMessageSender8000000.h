#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Sends message 0x08000000 to the linked actor, attaching its own proc link as user data.
class MessageSender8000000 : public act::MessageSender {
public:
    explicit MessageSender8000000(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    ~MessageSender8000000() override;

    void* getUserData() override { return &mProcLink; }

    /* 0x18 */ ksys::act::BaseProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x08000000;
};
KSYS_CHECK_SIZE_NX150(MessageSender8000000, 0x28);

}  // namespace uking::ai
