#include "Game/Actor/Action/actionEnemyFortressChatSpeak.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::action {

EnemyFortressChatSpeak::EnemyFortressChatSpeak(const InitArg& arg)
    : EnemyFortressChatTalk(arg), mSpeakSender(&mActor->getMessageTransceiver(), mActor),
      mViewTargetSender(&mActor->getMessageTransceiver(), mActor) {}

EnemyFortressChatSpeak::~EnemyFortressChatSpeak() = default;

bool EnemyFortressChatSpeak::init_(sead::Heap* heap) {
    if (!EnemyFortressChatTalk::init_(heap))
        return false;

    ksys::act::BaseProc* actor = mActor;
    mSpeakSender.mProcLink.mLock.lock();
    mSpeakSender.mProcLink.mLink.acquire(actor, false);
    mSpeakSender.mProcLink.mLock.unlock();
    return true;
}

void EnemyFortressChatSpeak::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyFortressChatTalk::enter_(params);
}

void EnemyFortressChatSpeak::leave_() {
    EnemyFortressChatTalk::leave_();
}

void EnemyFortressChatSpeak::loadParams_() {
    EnemyFortressChatTalk::loadParams_();
}

void EnemyFortressChatSpeak::calc_() {
    EnemyFortressChatTalk::calc_();
}

void EnemyFortressChatSpeak::sendChatMessage() {
    mSpeakSender.sendMessageToProcLink(mTargetActor_d, true);
}

bool EnemyFortressChatSpeak::isExpectedChatAck(const ksys::MessageAck& ack) const {
    return ack.getType().value == 0x800009e;
}

// NON_MATCHING: clang devirtualises the resetPayload call to a direct call instead of dispatching
// through the receiver's vtable.
bool EnemyFortressChatSpeak::handleMessage_(const ksys::Message& message) {
    if (EnemyFortressChatTalk::handleMessage_(message))
        return true;

    if (!mViewTargetRequest.receive(message))
        return false;

    ksys::act::BaseProcLink* partner = pickRandomChatPartnerWithEnemyFlag();
    mViewTargetSender.mProcLink.mLock.lock();
    mViewTargetSender.mProcLink.mLink = *partner;
    mViewTargetSender.mProcLink.mLock.unlock();

    mViewTargetSender.sendMessageOnProcessingThread(mViewTargetRequest.mSource, true);

    mViewTargetRequest.reset();
    mViewTargetRequest.resetPayload();
    return true;
}

// Defined in this file so that clang can inline them into ~EnemyFortressChatSpeak, like in the
// original.
MessageSenderFortressChatSpeak::~MessageSenderFortressChatSpeak() {}
MessageSenderFortressChatViewTarget::~MessageSenderFortressChatViewTarget() {}

}  // namespace uking::action
