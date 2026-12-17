#pragma once

#include "Game/Actor/actGuardianAimBeamState.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GuardianAimBeam : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GuardianAimBeam, ksys::act::ai::Action)
public:
    explicit GuardianAimBeam(const InitArg& arg);
    ~GuardianAimBeam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Initialises the aim beam state and starts aiming. The beam effect called @a beamEffectName
    /// is emitted by the state; an empty name means that no beam effect is used.
    virtual void startAimBeam(const char* beamEffectName);
    /// Returns how long the beam stays aimed at its target, in frames.
    virtual f32 getAimTime();

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mTargetOffset_s{};
    // static_param at offset 0x28
    const float* mTargetOffsetY_s{};
    // static_param at offset 0x30
    const float* mFluctuationRange_s{};
    // static_param at offset 0x38
    const float* mFluctuationTime_s{};
    // static_param at offset 0x40
    const float* mFluctuationSpan_s{};
    // static_param at offset 0x48
    sead::SafeString mNodeName_s{};
    // static_param at offset 0x58
    const sead::Vector3f* mNodeOffset_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};

    uking::act::GuardianAimBeamState mAimBeamState;  // 0x68
};
KSYS_CHECK_SIZE_NX150(GuardianAimBeam, 0x160);

}  // namespace uking::action
