#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::action {

class MessageSenderFortressChatTurn : public act::MessageSender {
public:
    explicit MessageSenderFortressChatTurn(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}
    ~MessageSenderFortressChatTurn() override = default;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x800009d;
};
KSYS_CHECK_SIZE_NX150(MessageSenderFortressChatTurn, 0x30);

}  // namespace uking::action
