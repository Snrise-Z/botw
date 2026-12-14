#include "Game/Actor/Action/actionPriestBossClonesSpawn.h"

#include "Game/Actor/System/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiParam.h"

namespace uking::action {

PriestBossClonesSpawn::PriestBossClonesSpawn(const InitArg& arg)
    : PriestBossClonesSpawnForDemo(arg), mSender(&mActor->getMessageTransceiver()) {}

PriestBossClonesSpawn::~PriestBossClonesSpawn() = default;

bool PriestBossClonesSpawn::init_(sead::Heap* heap) {
    return PriestBossClonesSpawnForDemo::init_(heap);
}

void PriestBossClonesSpawn::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mASNameForAITree_s != "default")
        storeDynamicParamImpl(mASNameForAITree_s, "ASName", &ksys::act::ai::ParamPack::setString);

    PriestBossClonesSpawnForDemo::enter_(params);

    const bool zeroDelay = *mDelayFrame_d == 0;
    mPendingActorFlagReset = zeroDelay;
    getActor()->getActorFlags2().change(ksys::act::Actor::ActorFlag2::Invisible, zeroDelay);
    setDelayFrame(*mDelayFrame_d);
    mRegisteredWithMetaAIUnit = false;
}

void PriestBossClonesSpawn::leave_() {
    PriestBossClonesSpawnForDemo::leave_();
    registerWithMetaAIUnit();
}

void PriestBossClonesSpawn::loadParams_() {
    PriestBossClonesSpawnForDemo::loadParams_();
    getStaticParam(&mASNameForAITree_s, "ASNameForAITree");
    getDynamicParam(&mDelayFrame_d, "DelayFrame");
}

void PriestBossClonesSpawn::calc_() {
    if (mPendingActorFlagReset && mElapsedFrames >= 1.0f) {
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
        mPendingActorFlagReset = false;
    }

    PriestBossClonesSpawnForDemo::calc_();

    if (isMoveFinished())
        registerWithMetaAIUnit();
}

void PriestBossClonesSpawn::registerWithMetaAIUnit() {
    if (mRegisteredWithMetaAIUnit)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (getPriestBossMetaAIUnit() && getPriestBossMetaAIUnit()->acquireActor(&accessor)) {
        auto* proc = getActor();
        mSender.mPayload.mLock.lock();
        mSender.mPayload.mCommand = 4;
        mSender.mPayload.mIsDone = 0;
        mSender.mPayload.mLink.acquire(proc, false);
        mSender.mPayload.mLock.unlock();
        mSender.sendMessage(*accessor.getMessageTransceiverId(), false);
    }
    mRegisteredWithMetaAIUnit = true;
}

bool PriestBossClonesSpawn::canFinish() {
    if (!getPriestBossMetaAIUnit())
        return true;

    using Flag = uking::act::PriestBossMetaAIUnit::Flag;
    return !getPriestBossMetaAIUnit()->mFlags.isOnBit(Flag(Flag::IsClonesSpawned));
}

}  // namespace uking::action
