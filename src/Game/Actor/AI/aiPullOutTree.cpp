#include "Game/Actor/AI/aiPullOutTree.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

/// Clears the payload of @a receiver through its base-class interface.
void resetReceiver(act::MessageReceiverLink& receiver) {
    receiver.resetPayload();
}

}  // namespace

// Message types used by the tree pulling commands. TODO: name them once the tree actor's side is
// decompiled.
static constexpr u32 cReadyMessageType = 0x0800001a;
static constexpr u32 cReleaseMessageType = 0x08000019;

PullOutTree::PullOutTree(const InitArg& arg) : ksys::act::ai::Ai(arg), mSender(*mActor) {}

PullOutTree::~PullOutTree() = default;

// Defined in this file so that clang can inline it into ~PullOutTree, like in the original.
MessageSenderPullOutTreeRequest::~MessageSenderPullOutTreeRequest() {}

void* MessageSenderPullOutTreeRequest::getUserData() {
    return &mPayload;
}

bool MessageReceiverPullOutTreeReady::receive(const ksys::Message& message) {
    if (message.getType().value != cReadyMessageType)
        return false;

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void PullOutTree::getTargetActorPos(sead::Vector3f& pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    accessor.getActorMtx().getTranslation(pos);
}

bool PullOutTree::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PullOutTree::enter_(ksys::act::ai::InlineParamPack* params) {
    mSender.sendMessageToProcLink(mTargetActor_d, true);

    sead::Vector3f pos;
    getTargetActorPos(pos);

    if (uking::act::isPosInMtxFrontConeHorizontal(pos, mActor->getMtx(), *mTurnAng_s))
        changeToMove();
    else
        changeToRotateChild();
}

void PullOutTree::changeToRotateChild() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f pos;
    getTargetActorPos(pos);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("回転", &pack);
}

void PullOutTree::changeToMove() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f pos;
    getTargetActorPos(pos);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("移動", &pack);
}

void PullOutTree::changeToSpawnWaitChild() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f pos;
    getTargetActorPos(pos);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("生成待機", &pack);
}

// NON_MATCHING: clang keeps more of the matrix-vector product's intermediate values in registers
// and schedules the floating-point operations in a different order; the computed position is the
// same.
void PullOutTree::changeToEquipChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addActor(*mTargetActor_d, "TargetActor", -1);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    const sead::Vector3f pos =
        accessor.getActorMtx() *
        ksys::act::GlobalParameter::instance()->getGlobalParam()->mTreeWeaponEquipTransOffset.ref();

    pack.addVec3(pos, "TargetPos", -1);
    changeChild("装備", &pack);
}

// NON_MATCHING: register allocation and instruction scheduling differ (the original keeps the
// actor pointer live across the body-hit helper calls while this build reloads it); the logic is
// identical.
void PullOutTree::calc_() {
    auto* child = getCurrentChild();

    if (isCurrentChild("回転") || isCurrentChild("移動")) {
        if (!mTargetActor_d->hasProc()) {
            setFailed();
            return;
        }
    }

    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }

        if (isCurrentChild("回転")) {
            changeToMove();
            return;
        }

        if (isCurrentChild("移動")) {
            if (!mReceiver.mReceived) {
                changeToSpawnWaitChild();
                return;
            }
            changeToEquipChild();
            mReceiver.mReceived = false;
            mReceiver.mLink.reset();
            resetReceiver(mReceiver);
            return;
        }

        if (isCurrentChild("生成待機"))
            setFailed();
        else
            setFinished();
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("生成待機") && mReceiver.mReceived) {
        changeToEquipChild();
        mReceiver.mReceived = false;
        mReceiver.mLink.reset();
        resetReceiver(mReceiver);
        return;
    }

    if (isCurrentChild("移動")) {
        if (!uking::act::hasBodyHitsForActor(mActor, false))
            return;

        const s32 num = uking::act::getNumBodyHitsForActor(mActor);
        for (s32 i = 0; i < num; ++i) {
            if (uking::act::getBodyHit(mActor, i)->mLink == *mTargetActor_d) {
                if (!mReceiver.mReceived) {
                    changeToSpawnWaitChild();
                    return;
                }
                changeToEquipChild();
                mReceiver.mReceived = false;
                mReceiver.mLink.reset();
                resetReceiver(mReceiver);
                return;
            }
        }
        return;
    }

    if (isCurrentChild("引き抜き中")) {
        if (!mTargetActor_d->hasProc()) {
            setFailed();
            return;
        }
    }
}

// NON_MATCHING: register allocation and instruction scheduling of the release message send
// differ; the logic is identical.
void PullOutTree::leave_() {
    mReceiver.mReceived = false;
    mReceiver.mLink.reset();
    resetReceiver(mReceiver);

    if (mTargetActor_d->hasProcInCalcState()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        const ksys::MesTransceiverId* id = accessor.getMessageTransceiverId();
        mActor->sendMessageMaybe(*id, ksys::MessageType(cReleaseMessageType), nullptr, false);
    }
}

bool PullOutTree::handleMessage_(const ksys::Message& message) {
    if (mReceiver.mReceived)
        return false;
    return mReceiver.receive(message) != 0;
}

void PullOutTree::loadParams_() {
    getStaticParam(&mTurnAng_s, "TurnAng");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
