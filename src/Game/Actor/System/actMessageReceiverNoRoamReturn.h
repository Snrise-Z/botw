#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverNoRoamReturn : public MessageReceiverLink {
public:
    ~MessageReceiverNoRoamReturn() override;
    int receive(const ksys::Message& message) override;
    void resetPayload() override;

private:
    struct Payload {
        /* 0x00 */ u8 value;
        /* 0x04 */ SpinLock lock;
    };
};
KSYS_CHECK_SIZE_NX150(MessageReceiverNoRoamReturn, 0x38);

}  // namespace uking::act
