#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverGerudoHeroSoulGift : public MessageReceiverLink {
public:
    ~MessageReceiverGerudoHeroSoulGift() override;
    bool receive(const ksys::Message& message) override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverGerudoHeroSoulGift, 0x38);

}  // namespace uking::act
