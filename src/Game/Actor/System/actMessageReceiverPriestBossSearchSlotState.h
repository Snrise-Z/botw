#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverPriestBossSearchSlotState : public MessageReceiverLink {
public:
    ~MessageReceiverPriestBossSearchSlotState() override;
    int receive(const ksys::Message& message) override;

private:
    struct Slot {
        /* 0x00 */ u32 index;
        /* 0x08 */ ksys::act::BaseProcLink link;
    };
    struct Payload {
        /* 0x00 */ Slot slot;
        /* 0x18 */ SpinLock lock;
    };

    /* 0x38 */ Slot mSlot;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossSearchSlotState, 0x50);

}  // namespace uking::act
