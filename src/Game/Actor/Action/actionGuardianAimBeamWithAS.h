#pragma once

#include "Game/Actor/Action/actionGuardianAimBeam.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GuardianAimBeamWithAS : public GuardianAimBeam {
    SEAD_RTTI_OVERRIDE(GuardianAimBeamWithAS, GuardianAimBeam)
public:
    explicit GuardianAimBeamWithAS(const InitArg& arg);
    ~GuardianAimBeamWithAS() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void startAimBeam(const char* beamEffectName) override;
    f32 getAimTime() override;

protected:
    void calc_() override;

    // static_param at offset 0x160
    const bool* mIsChangeable_s{};
    // static_param at offset 0x168
    sead::SafeString mASName_s{};

    /// Whether the aim beam was started, i.e. whether the Aim animation sequence event fired.
    bool mAimBeamActive = false;  // 0x178
};
KSYS_CHECK_SIZE_NX150(GuardianAimBeamWithAS, 0x180);

}  // namespace uking::action
