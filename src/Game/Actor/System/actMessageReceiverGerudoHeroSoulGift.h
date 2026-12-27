#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverGerudoHeroSoulGift : public MessageReceiverLink {
public:
    ~MessageReceiverGerudoHeroSoulGift() override;
    bool receive(const ksys::Message& message) override;

    bool receiveGerudoHeroSoulGift(const ksys::Message& message) {
        if (message.getType().value != cMessageType)
            return false;

        mReceived = true;
        mSource = message.getSource();
        return true;
    }

private:
    static constexpr u32 cMessageType = 0x0800009b;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverGerudoHeroSoulGift, 0x38);

}  // namespace uking::act
