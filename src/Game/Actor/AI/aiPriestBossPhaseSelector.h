#pragma once

#include "Game/Actor/AI/aiPriestBoss.h"
#include "Game/Actor/AI/aiPriestBossPhase.h"

namespace uking::ai {

class PriestBossPhaseSelector : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossPhaseSelector, PriestBoss)
public:
    explicit PriestBossPhaseSelector(const InitArg& arg);
    ~PriestBossPhaseSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x40
    const bool* mIsSelectOnlyOnce_s{};

private:
    void selectPhase(PhaseIndex phase);

    PhaseIndex mCurrentPhase = PhaseIndex::Finish;
    PhaseIndex mPreviousPhase = PhaseIndex::Finish;
    /// Set after the first selection attempt, even if the phase has no child.
    bool mSelectionAttempted = false;
};
KSYS_CHECK_SIZE_NX150(PriestBossPhaseSelector, 0x58);

}  // namespace uking::ai
