#include "Game/Actor/AI/aiMessageReceiverAttackerNotice.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Attacker notice message type.
static constexpr u32 cMessageType = 0x08000017;

// NON_MATCHING: the two link reset addresses are recomputed instead of one being kept in a
// register (pure register allocation difference).
MessageReceiverAttackerNotice::~MessageReceiverAttackerNotice() = default;

// NON_MATCHING: the destination address for the first link copy is materialised after the
// spin lock's acquire loop, and the source/destination of the second copy are materialised in
// the opposite order (pure instruction scheduling differences).
bool MessageReceiverAttackerNotice::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mSenderLink = payload->senderLink;
    mTargetLink = payload->targetLink;
    mTargetMtx = payload->targetMtx;
    payload->lock.unlock();

    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(payload->senderLink.getProc(nullptr, nullptr));
    mLink.acquire(actor, false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

}  // namespace uking::ai
