#include "Game/Actor/Action/actionEnemyFortressChatTurn.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::action {

// NON_MATCHING: register allocation and instruction scheduling differ (the original keeps the
// actor pointer live across the spin lock and initialises the sender member in a different order);
// the logic is identical.
EnemyFortressChatTurn::EnemyFortressChatTurn(const InitArg& arg)
    : EnemyFortressChatLookBase(arg), mSender(&mActor->getMessageTransceiver()) {
    ksys::act::BaseProc* actor = mActor;
    mSender.mProcLink.mLock.lock();
    mSender.mProcLink.mLink.acquire(actor, false);
    mSender.mProcLink.mLock.unlock();
}

// NON_MATCHING: the sender's proc link is reset once more than in the original (the reset is
// idempotent, so the behaviour is identical) and register allocation / schedule differ.
EnemyFortressChatTurn::~EnemyFortressChatTurn() {
    mSender.mProcLink.mLink.reset();
}

bool EnemyFortressChatTurn::init_(sead::Heap* heap) {
    if (!EnemyFortressChatLookBase::init_(heap))
        return false;

    ksys::act::BaseProc* actor = mActor;
    mSender.mProcLink.mLock.lock();
    mSender.mProcLink.mLink.acquire(actor, false);
    mSender.mProcLink.mLock.unlock();
    return true;
}

void EnemyFortressChatTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyFortressChatLookBase::enter_(params);
}

void EnemyFortressChatTurn::leave_() {
    EnemyFortressChatLookBase::leave_();
}

void EnemyFortressChatTurn::loadParams_() {
    EnemyFortressChatLookBase::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void EnemyFortressChatTurn::calc_() {
    ksys::act::BaseProcLink* target = mTargetActor_d;
    mSender.mProcLink.mLock.lock();
    mSender.mProcLink.mLink = *target;
    mSender.mProcLink.mLock.unlock();

    EnemyFortressChatLookBase::calc_();
}

bool EnemyFortressChatTurn::isExpectedChatAck(const ksys::MessageAck& ack) const {
    return ack.getType().value == 0x800009d;
}

void EnemyFortressChatTurn::sendChatMessage(ksys::act::BaseProcLink* link) {
    mSender.sendMessageToProcLink(link, true);
}

// Defined in this file so that clang can inline it into ~EnemyFortressChatTurn, like in the
// original.
MessageSenderFortressChatTurn::~MessageSenderFortressChatTurn() {}

}  // namespace uking::action
