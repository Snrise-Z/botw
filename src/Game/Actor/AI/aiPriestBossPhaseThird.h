#pragma once

#include "Game/Actor/AI/aiMessageSenderLifeRecoverParams.h"
#include "Game/Actor/AI/aiPriestBossPhase.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PriestBossPhaseThird : public PriestBossPhase {
    SEAD_RTTI_OVERRIDE(PriestBossPhaseThird, PriestBossPhase)
public:
    explicit PriestBossPhaseThird(const InitArg& arg);
    ~PriestBossPhaseThird() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    void onPhaseLifeThresholdReached() override;
    bool isPhaseLifeThresholdReached() const override;
    bool getPhaseLifeRatio(f32* ratio) const override;
    void sleepPhaseActors() override;
    PhaseIndex getPhaseIndex() const override;

protected:
    // static_param at offset 0x80
    const int* mBreakIronBallCount_s{};
    /// Sends the phase's life recovery parameters to the entry actors.
    MessageSenderLifeRecoverParams mSender;  // 0x88
};
KSYS_CHECK_SIZE_NX150(PriestBossPhaseThird, 0xb8);

}  // namespace uking::ai
