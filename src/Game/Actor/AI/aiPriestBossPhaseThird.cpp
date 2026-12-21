#include "Game/Actor/AI/aiPriestBossPhaseThird.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actLifeRecoverParams.h"

namespace uking::ai {

PriestBossPhaseThird::PriestBossPhaseThird(const InitArg& arg)
    : PriestBossPhase(arg), mSender(*getActor()) {}

PriestBossPhaseThird::~PriestBossPhaseThird() = default;

bool PriestBossPhaseThird::init_(sead::Heap* heap) {
    return PriestBossPhase::init_(heap);
}

// NON_MATCHING: the compiler loads all three translation components before adding to them and
// stores them together, whereas the original updates and stores one component at a time. The
// values and order of the additions are identical.
void PriestBossPhaseThird::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossPhase::enter_(params);

    ksys::act::ActorLinkConstDataAccess accessor;
    if (acquireEntryActor(1, &accessor)) {
        sead::Matrix34f mtx = getActor()->getMtx();
        sead::Vector3f offset(0.0f, 5.0f, 0.0f);
        mtx.setTranslation(mtx.getTranslation() + offset);
        accessor.setProperties(mtx, nullptr, nullptr, nullptr, false, 0, -1);
    } else {
        setFailed();
    }

    if (acquireEntryActor(0, &accessor))
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);

    auto* unit = getPriestBossMetaAIUnit();
    unit->mIronBallHitCountRequired = *mBreakIronBallCount_s;
}

void PriestBossPhaseThird::calc_() {
    PriestBossPhase::calc_();
}

void PriestBossPhaseThird::leave_() {
    PriestBossPhase::leave_();
}

void PriestBossPhaseThird::loadParams_() {
    PriestBossPhase::loadParams_();
    getStaticParam(&mBreakIronBallCount_s, "BreakIronBallCount");
}

void PriestBossPhaseThird::onPhaseLifeThresholdReached() {
    if (!aoc::HardModeManager::instance() ||
        !aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode) ||
        !aoc::HardModeManager::instance()->isHardModeChangeOn(
            aoc::HardModeManager::HardModeChange::EnableLifeRegen)) {
        return;
    }

    ksys::act::LifeRecoverParams params;
    ksys::act::BaseProcLink link;
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!acquireEntryActor(1, &accessor))
        return;

    accessor.linkAcquire(&link);
    if (!link.hasProc())
        return;

    auto* actor = sead::DynamicCast<ksys::act::Actor>(link.getProc(nullptr, nullptr));
    // The boss parts are only set up for life recovery if they already expose a life recover info.
    actor->getLifeRecoverInfo();

    ksys::act::getLifeRecoverParams(&params, actor);
    params.mMaxLife = static_cast<s32>(*mPercentLifeTransition_s * *mMetaAIMaxLife_a);

    mSender.setParams(params);
    mSender.sendMessageToActor(*actor, true);
}

bool PriestBossPhaseThird::isPhaseLifeThresholdReached() const {
    return PriestBossPhase::isPhaseLifeThresholdReached();
}

bool PriestBossPhaseThird::getPhaseLifeRatio(f32* ratio) const {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!acquireEntryActor(1, &accessor))
        return false;

    if (!accessor.isStateCalc())
        return false;

    const f32 life = accessor.actorGetLife();
    const f32 max_life = accessor.actorGetMaxLife();
    *ratio = (max_life - life) / (max_life * -0.5f) + 1.0f;
    return true;
}

void PriestBossPhaseThird::sleepPhaseActors() {}

PhaseIndex PriestBossPhaseThird::getPhaseIndex() const {
    return PhaseIndex::Third;
}

}  // namespace uking::ai
