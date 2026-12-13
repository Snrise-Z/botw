#include "Game/Actor/AI/aiFriendCallAction.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

FriendCallAction::FriendCallAction(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mSender(&mActor->getMessageTransceiver()) {}

FriendCallAction::~FriendCallAction() = default;

bool FriendCallAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void FriendCallAction::enter_(ksys::act::ai::InlineParamPack* params) {
    // Reset the receiver through its base so resetPayload goes through the receiver's vtable.
    uking::act::MessageReceiverLink& receiver = mReceiver;
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();

    sendCallMessageAndChangeToCallChild();
}

void FriendCallAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void FriendCallAction::sendCallMessageAndChangeToCallChild() {
    sead::Vector3f target_pos;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    accessor.getActorMtx().getTranslation(target_pos);

    ksys::act::Actor* actor = mActor;
    mSender.mTargetLink.mLock.lock();
    mSender.mTargetLink.mLink.acquire(actor, false);
    mSender.mTargetLink.mLock.unlock();
    mSender.sendMessage(*accessor.getMessageTransceiverId(), true);

    // Reset the receiver through its base so resetPayload goes through the receiver's vtable.
    uking::act::MessageReceiverLink& receiver = mReceiver;
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("呼ぶ", &pack);
}

void FriendCallAction::changeToWaitChild() {
    sead::Vector3f target_pos;
    getActorPos(&target_pos, mTargetActor_d);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("待つ", &pack);
}

void FriendCallAction::changeToActionChild() {
    sead::Vector3f target_pos;
    getActorPos(&target_pos, mTargetActor_d);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    changeChild("アクション", &pack);
}

bool FriendCallAction::isTargetNear() const {
    sead::Vector3f target_pos;
    getActorPos(&target_pos, mTargetActor_d);

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    target_pos.x -= actor_pos.x;
    target_pos.y -= actor_pos.y;
    target_pos.z -= actor_pos.z;

    if (sead::Mathf::sqrt(target_pos.x * target_pos.x + target_pos.z * target_pos.z) >
        *mNearDistH_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s))
        return false;

    return *mNearDistVMin_s < target_pos.y && target_pos.y < *mNearDistVMax_s;
}

void FriendCallAction::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("呼ぶ")) {
            if (mSender.mAckSuccess)
                changeToWaitChild();
            else
                setFailed();
        } else if (isCurrentChild("待つ")) {
            if (isTargetNear())
                changeToActionChild();
            else
                setFailed();
        } else {
            setFinished();
        }
    } else if (child->isChangeable()) {
        if (!isCurrentChild("呼ぶ")) {
            if (!mTargetActor_d->hasProc() || mReceiver.mReceived) {
                setFailed();
                return;
            }
        }

        if (isCurrentChild("待つ")) {
            if (isTargetNear())
                changeToActionChild();
        }
    }

    sead::Vector3f target_pos;
    getActorPos(&target_pos, mTargetActor_d);
    child->setDynamicParam(target_pos, "TargetPos");
}

bool FriendCallAction::handleMessage_(const ksys::Message& message) {
    mReceiver.receive(message);

    if (*mTargetActor_d == mReceiver.mLink)
        return true;

    // Reset the receiver through its base so resetPayload goes through the receiver's vtable.
    uking::act::MessageReceiverLink& receiver = mReceiver;
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();
    return false;
}

bool FriendCallAction::handleAck_(const ksys::MessageAck& ack) {
    return mSender.handleAck(ack);
}

void FriendCallAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mNearDistH_s, "NearDistH");
    getStaticParam(&mNearDistVMax_s, "NearDistVMax");
    getStaticParam(&mNearDistVMin_s, "NearDistVMin");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
