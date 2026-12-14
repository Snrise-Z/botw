#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

/// Tells the nearby actors that a Gerudo hero soul has been gifted.
class MessageSenderGerudoHeroSoulGift : public act::MessageSender {
public:
    explicit MessageSenderGerudoHeroSoulGift(ksys::MessageTransceiverBase* transceiver)
        : act::MessageSender(transceiver, cMessageType) {}

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800009b;
};
KSYS_CHECK_SIZE_NX150(MessageSenderGerudoHeroSoulGift, 0x18);

}  // namespace uking::ai
