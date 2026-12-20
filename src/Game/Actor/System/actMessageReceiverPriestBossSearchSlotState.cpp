#define MESSAGE_RECEIVER_PRIEST_BOSS_SEARCH_SLOT_STATE_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/System/actMessageReceiverPriestBossSearchSlotState.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

MessageReceiverPriestBossSearchSlotState::~MessageReceiverPriestBossSearchSlotState() = default;

// TODO: give the message types proper names once the senders are decompiled.
static constexpr u32 cMessageType = 0x080000d3;

bool MessageReceiverPriestBossSearchSlotState::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    auto& slot = mSlot;
    payload->lock.lock();
    slot = payload->slot;
    payload->lock.unlock();

    mLink = payload->slot.link;
    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::act
