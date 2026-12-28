#include "Game/Actor/AI/aiPriestBossPhaseSelector.h"

#include "Game/Actor/actPriestBossMetaAIUnit.h"

namespace uking::ai {

PriestBossPhaseSelector::PriestBossPhaseSelector(const InitArg& arg) : PriestBoss(arg) {}

PriestBossPhaseSelector::~PriestBossPhaseSelector() = default;

bool PriestBossPhaseSelector::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

inline void PriestBossPhaseSelector::selectPhase(PhaseIndex phase) {
    switch (phase) {
    case PhaseIndex::First:
        changeChild("第一段階");
        break;
    case PhaseIndex::Second:
        changeChild("第二段階");
        break;
    case PhaseIndex::Third:
        changeChild("第三段階");
        break;
    case PhaseIndex::Fourth:
        changeChild("第四段階");
        break;
    }
    mSelectionAttempted = true;
}

void PriestBossPhaseSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBoss::enter_(params);

    auto* unit = getPriestBossMetaAIUnit();
    if (!unit)
        return;

    mCurrentPhase = unit->mPhase;
    mPreviousPhase = mCurrentPhase;
    selectPhase(mCurrentPhase);
}

// NON_MATCHING: comparing the two PhaseIndex values reuses the values just read from the
// selector and the unit instead of reloading both members after the assignments.
void PriestBossPhaseSelector::calc_() {
    PriestBoss::calc_();

    auto* unit = getPriestBossMetaAIUnit();
    if (!unit)
        return;

    mPreviousPhase = mCurrentPhase;
    mCurrentPhase = unit->mPhase;
    if (mCurrentPhase != mPreviousPhase && (!*mIsSelectOnlyOnce_s || !mSelectionAttempted))
        selectPhase(mCurrentPhase);

    if (auto* child = getCurrentChild()) {
        if (child->isFinished())
            setFinished();
        else if (child->isFailed())
            setFailed();
    }
}

void PriestBossPhaseSelector::leave_() {
    PriestBoss::leave_();
}

void PriestBossPhaseSelector::loadParams_() {
    PriestBoss::loadParams_();
    getStaticParam(&mIsSelectOnlyOnce_s, "IsSelectOnlyOnce");
}

}  // namespace uking::ai
