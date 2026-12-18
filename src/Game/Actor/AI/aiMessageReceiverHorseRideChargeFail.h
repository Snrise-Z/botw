#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message telling the rider that the horse ride charge failed.
class MessageReceiverHorseRideChargeFail : public uking::act::MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

    /// Clears the received flag and the link to the sender.
    void reset() {
        mReceived = false;
        mLink.reset();
    }

    friend class HorseRideChargeAttack;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverHorseRideChargeFail, 0x38);

}  // namespace uking::ai
