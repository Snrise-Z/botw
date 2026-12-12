#include "Game/Actor/System/actMessageReceiverEnemyNotice.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

// TODO: give the message type a proper name once the sender is decompiled.
static constexpr u32 cMessageType = 0x08000006;

// NON_MATCHING: the addresses for the two link resets are recomputed instead of one being
// kept in a register (pure register allocation difference).
MessageReceiverEnemyNotice::~MessageReceiverEnemyNotice() = default;

// NON_MATCHING: the destination address for the link copy is computed after the spin lock's
// acquire loop instead of before it (pure instruction scheduling difference).
int MessageReceiverEnemyNotice::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mSenderLink = payload->senderLink;
    mTargetLink = payload->targetLink;
    mCommand = payload->command;
    mValue = payload->value;
    mTargetPos = payload->targetPos;
    mFlag = payload->flag;
    payload->lock.unlock();

    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(payload->targetLink.getProc(nullptr, nullptr));
    mLink.acquire(actor, false);

    mReceived = true;
    mSource = message.getSource();
    return true;
}

// NON_MATCHING: the zero vector is written with three single-word stores instead of a
// combined pair plus word store, and the addresses for the link resets are recomputed
// instead of kept in a register (pure code generation differences).
void MessageReceiverEnemyNotice::resetPayload() {
    mValue = 0x7fffffff;
    mCommand = 0;
    mTargetPos = sead::Vector3f::zero;
    mTargetLink.reset();
    mSenderLink.reset();
    mFlag = 0;
}

}  // namespace uking::act
