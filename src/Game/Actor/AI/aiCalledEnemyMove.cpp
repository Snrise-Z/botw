#include "Game/Actor/AI/aiCalledEnemyMove.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CalledEnemyMove::CalledEnemyMove(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mMessageSender(&mActor->getMessageTransceiver()) {}

CalledEnemyMove::~CalledEnemyMove() = default;

bool CalledEnemyMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void CalledEnemyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mTargetActor_d && mTargetActor_d->hasProc())
        changeToApproachChild();
    else
        setFailed();
}

void CalledEnemyMove::leave_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    ksys::act::BaseProc* actor = mActor;
    mMessageSender.mProcLink.mLock.lock();
    mMessageSender.mProcLink.mLink.acquire(actor, false);
    mMessageSender.mProcLink.mLock.unlock();

    mMessageSender.sendMessage(*accessor.getMessageTransceiverId(), true);
}

void CalledEnemyMove::calc_() {
    if (!mTargetActor_d || !mTargetActor_d->hasProc()) {
        setFailed();
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("近づき")) {
            if (child->isFinished())
                changeToWaitChild();
            else
                setFailed();
        } else if (isCurrentChild("待機")) {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
        }
    } else if (child->isChangeable()) {
        f32 caller_x;
        f32 caller_z;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(mTargetActor_d, &accessor);
            const sead::Vector3f& caller_pos = accessor.getActorMtx().getTranslation();
            caller_x = caller_pos.x;
            caller_z = caller_pos.z;
        }
        const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();
        const f32 dx = actor_pos.x - caller_x;
        const f32 dz = actor_pos.z - caller_z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mLostDist_s)
            setFailed();
    }

    if (isCurrentChild("近づき")) {
        sead::Vector3f target_pos;
        getPosInFrontOfCaller(&target_pos);
        child->getDynamicParamImpl<sead::Vector3f>(
            &target_pos, "TargetPos",
            &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                         ksys::AIDefParamType::Vec3>);
    } else if (isCurrentChild("待機")) {
        sead::Vector3f target_pos;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(mTargetActor_d, &accessor);
            accessor.getActorMtx().getTranslation(target_pos);
        }
        child->getDynamicParamImpl<sead::Vector3f>(
            &target_pos, "TargetPos",
            &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                         ksys::AIDefParamType::Vec3>);
    }
}

void CalledEnemyMove::changeToApproachChild() {
    sead::Vector3f pos;
    getPosInFrontOfCaller(&pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("近づき", &pack);
}

void CalledEnemyMove::changeToWaitChild() {
    sead::Vector3f pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(pos);
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("待機", &pack);
}

void CalledEnemyMove::getPosInFrontOfCaller(sead::Vector3f* pos) {
    if (!pos)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    accessor.getActorMtx().getTranslation(*pos);

    sead::Vector3f forward;
    accessor.getActorMtx().getBase(forward, 2);
    forward.normalize();
    *pos += forward * *mWaitDist_s;
}

void CalledEnemyMove::loadParams_() {
    getStaticParam(&mLostDist_s, "LostDist");
    getStaticParam(&mWaitDist_s, "WaitDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
