#include "Game/Actor/AI/aiMessageReceiverLaunchUp.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Launch up message type.
static constexpr u32 cMessageType = 0x080000a9;

MessageReceiverLaunchUp::~MessageReceiverLaunchUp() = default;

// NON_MATCHING: the destination address for the link copy is materialised after the spin lock's
// acquire loop instead of before it (pure instruction scheduling difference).
bool MessageReceiverLaunchUp::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mTargetLink = payload->link;
    mLaunchPos = payload->pos;
    payload->lock.unlock();

    auto* actor = sead::DynamicCast<ksys::act::Actor>(payload->link.getProc(nullptr, nullptr));
    mLink.acquire(actor, false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
