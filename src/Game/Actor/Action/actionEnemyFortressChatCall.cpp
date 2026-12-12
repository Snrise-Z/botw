#include "Game/Actor/Action/actionEnemyFortressChatCall.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::action {

// NON_MATCHING: register allocation and instruction scheduling differ (the original keeps the
// actor pointer live across the spin lock and initialises the sender member in a different order);
// the logic is identical.
EnemyFortressChatCall::EnemyFortressChatCall(const InitArg& arg)
    : EnemyFortressChatTalk(arg), mSender(&mActor->getMessageTransceiver()) {
    ksys::act::BaseProc* actor = mActor;
    mSender.mProcLink.mLock.lock();
    mSender.mProcLink.mLink.acquire(actor, false);
    mSender.mProcLink.mLock.unlock();
}

// NON_MATCHING: the sender's proc link is reset once more than in the original (the reset is
// idempotent, so the behaviour is identical) and register allocation / schedule differ.
EnemyFortressChatCall::~EnemyFortressChatCall() {
    mSender.mProcLink.mLink.reset();
}

bool EnemyFortressChatCall::init_(sead::Heap* heap) {
    if (!EnemyFortressChatTalk::init_(heap))
        return false;

    ksys::act::BaseProc* actor = mActor;
    mSender.mProcLink.mLock.lock();
    mSender.mProcLink.mLink.acquire(actor, false);
    mSender.mProcLink.mLock.unlock();
    return true;
}

void EnemyFortressChatCall::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyFortressChatTalk::enter_(params);
}

void EnemyFortressChatCall::leave_() {
    EnemyFortressChatTalk::leave_();
}

void EnemyFortressChatCall::loadParams_() {
    EnemyFortressChatTalk::loadParams_();
}

void EnemyFortressChatCall::calc_() {
    EnemyFortressChatTalk::calc_();
}

void EnemyFortressChatCall::sendChatMessage() {
    ksys::act::BaseProcLink* partner = pickRandomChatPartner();

    mSender.mProcLink.mLock.lock();
    mSender.mProcLink.mLink = *partner;
    mSender.mProcLink.mLock.unlock();

    mSender.sendMessageToProcLink(mTargetActor_d, true);
}

bool EnemyFortressChatCall::isExpectedChatAck(const ksys::MessageAck& ack) const {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    if (ack.getType().value != 0x800009c)
        return false;

    const ksys::MesTransceiverId& dest = ack.getDestination();
    const ksys::MesTransceiverId* id = accessor.getMessageTransceiverId();
    return dest.queue_id == id->queue_id && dest.id == id->id;
}

// Defined in this file so that clang can inline it into ~EnemyFortressChatCall, like in the
// original.
MessageSenderFortressChatCall::~MessageSenderFortressChatCall() {}

}  // namespace uking::action
