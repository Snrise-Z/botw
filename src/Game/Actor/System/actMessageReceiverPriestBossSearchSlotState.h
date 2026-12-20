#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverPriestBossSearchSlotState : public MessageReceiverLink {
public:
    /// The payload of the slot state messages: the sender's command and the actor it refers to.
    struct Slot {
        /* 0x00 */ u32 index;
        /* 0x08 */ ksys::act::BaseProcLink link;
    };

    ~MessageReceiverPriestBossSearchSlotState() override;
    bool receive(const ksys::Message& message) override;

    const Slot& getSlot() const { return mSlot; }

private:
    struct Payload {
        /* 0x00 */ Slot slot;
        /* 0x18 */ SpinLock lock;
    };

    /* 0x38 */ Slot mSlot{};
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossSearchSlotState, 0x50);

#ifndef MESSAGE_RECEIVER_PRIEST_BOSS_SEARCH_SLOT_STATE_EMIT_OUT_OF_LINE_DTOR
inline MessageReceiverPriestBossSearchSlotState::~MessageReceiverPriestBossSearchSlotState() =
    default;
#endif

}  // namespace uking::act
