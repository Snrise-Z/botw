#pragma once

#include "Game/Actor/Action/actionPriestBossAimBeam.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PriestBossAimBeamWithAS : public PriestBossAimBeam {
    SEAD_RTTI_OVERRIDE(PriestBossAimBeamWithAS, PriestBossAimBeam)
public:
    explicit PriestBossAimBeamWithAS(const InitArg& arg);
    ~PriestBossAimBeamWithAS() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void startAimBeam(const char* beamEffectName) override;

protected:
    void calc_() override;

    // static_param at offset 0x190
    sead::SafeString mASName_s{};
    /// Set once the "Aim" animation sequence trigger event has fired and the beam was started.
    bool mIsAimStarted{};  // 0x1a0
};
KSYS_CHECK_SIZE_NX150(PriestBossAimBeamWithAS, 0x1a8);

}  // namespace uking::action
