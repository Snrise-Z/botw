#include "Game/Actor/Action/actionSendNoticeMessageBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

SendNoticeMessageBase::SendNoticeMessageBase(const InitArg& arg)
    : OnetimeStopASPlay(arg), mSender(*getActor()) {}

// NON_MATCHING: the compiler recomputes the second payload-link address before resetting it
// instead of keeping it in a callee-saved register; the vtable stores and link resets are
// identical. Codegen only.
SendNoticeMessageBase::~SendNoticeMessageBase() = default;

bool SendNoticeMessageBase::init_(sead::Heap* heap) {
    return OnetimeStopASPlay::init_(heap);
}

void SendNoticeMessageBase::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
    setNoticeTarget();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::findLinkedActor(&accessor, getActor(), mTargetActorName_s);
    mSender.sendMessageToAccessor(accessor, true);
}

void SendNoticeMessageBase::leave_() {
    OnetimeStopASPlay::leave_();
}

void SendNoticeMessageBase::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getStaticParam(&mTargetActorName_s, "TargetActorName");
}

void SendNoticeMessageBase::calc_() {
    OnetimeStopASPlay::calc_();
}

void SendNoticeMessageBase::setNoticeTarget() {
    ksys::act::BaseProcLink* target_link = uking::ai::getEnemyTargetLink(getActor());
    ksys::act::Actor* actor = getActor();
    const sead::Vector3f* target_pos = uking::ai::getEnemyTargetPos(actor);

    mSender.mLock.lock();
    if (target_link)
        mSender.mTargetLink = *target_link;
    else
        mSender.mTargetLink.reset();
    mSender.mSenderLink.acquire(actor, false);
    mSender.mNoticeType = 0;
    mSender.mPriority = 2;
    mSender.mPos = *target_pos;
    mSender.mIsForce = false;
    mSender.mLock.unlock();
}

}  // namespace uking::action
