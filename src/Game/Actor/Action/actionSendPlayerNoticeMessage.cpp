#include "Game/Actor/Action/actionSendPlayerNoticeMessage.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

SendPlayerNoticeMessage::SendPlayerNoticeMessage(const InitArg& arg) : SendNoticeMessageBase(arg) {}

SendPlayerNoticeMessage::~SendPlayerNoticeMessage() = default;

bool SendPlayerNoticeMessage::init_(sead::Heap* heap) {
    return SendNoticeMessageBase::init_(heap);
}

void SendPlayerNoticeMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    SendNoticeMessageBase::enter_(params);
}

void SendPlayerNoticeMessage::leave_() {
    SendNoticeMessageBase::leave_();
}

void SendPlayerNoticeMessage::loadParams_() {
    SendNoticeMessageBase::loadParams_();
}

void SendPlayerNoticeMessage::calc_() {
    SendNoticeMessageBase::calc_();
}

void SendPlayerNoticeMessage::setNoticeTarget() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::BaseProcLink& player_link = uking::act::PlayerInfo::getSomeProcLink();
    ksys::act::acquireActor(&player_link, &accessor);

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    const f32 x = mtx.m[0][3];
    const f32 y = mtx.m[1][3];
    const f32 z = mtx.m[2][3];

    ksys::act::Actor* actor = getActor();
    mSender.mLock.lock();
    mSender.mTargetLink = player_link;
    mSender.mSenderLink.acquire(actor, false);
    mSender.mNoticeType = 0;
    mSender.mPriority = 2;
    mSender.mPos.set(x, y, z);
    mSender.mIsForce = false;
    mSender.mLock.unlock();
}

}  // namespace uking::action
