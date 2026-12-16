#pragma once

#include "Game/Actor/actGuardianAimBeamState.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PriestBossAimBeam : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PriestBossAimBeam, ksys::act::ai::Action)
public:
    explicit PriestBossAimBeam(const InitArg& arg);
    ~PriestBossAimBeam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Initialises the aim beam state and starts aiming. The beam effect called @a beamEffectName
    /// is emitted by the state; an empty name means that no beam effect is used.
    virtual void startAimBeam(const char* beamEffectName);
    /// Moves the aim of the beam towards @a pos.
    virtual void updateAimBeam(const sead::Vector3f& pos);
    /// Stops aiming and fades out the beam effects.
    virtual void endAimBeam();
    /// Computes where the beam should aim this frame and passes the result on to updateAimBeam.
    virtual void calcAimTarget();
    /// Casts a ray from @a start to @a end and writes the first hit position to @a hitPos.
    /// Returns whether the ray hit anything.
    virtual bool raycastBeam(const sead::Vector3f& start, const sead::Vector3f& end,
                             sead::Vector3f* hitPos);

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mAimLockFrame_s{};
    // static_param at offset 0x28
    const float* mTargetOffset_s{};
    // static_param at offset 0x30
    const float* mTargetOffsetY_s{};
    // static_param at offset 0x38
    const float* mFluctuationRange_s{};
    // static_param at offset 0x40
    const float* mFluctuationTime_s{};
    // static_param at offset 0x48
    const float* mFluctuationSpan_s{};
    // static_param at offset 0x50
    const float* mAimMaxLength_s{};
    // static_param at offset 0x58
    const bool* mAimOffToTarget_s{};
    // static_param at offset 0x60
    sead::SafeString mNodeName_s{};
    // static_param at offset 0x70
    const sead::Vector3f* mNodeOffset_s{};
    // dynamic_param at offset 0x78
    sead::Vector3f* mAimTargetPos_d{};

    uking::act::GuardianAimBeamState mAimBeamState;  // 0x80
    /// Whether the aim beam is running, i.e. whether mAimBeamState has been initialised.
    bool mAimBeamActive = false;  // 0x178
    /// Only zero-initialised by the constructor; no code in the binary reads or writes it, so its
    /// purpose is unknown. Kept so that the offsets of the following members are unchanged.
    sead::Vector3f _17c{sead::Vector3f::zero};  // 0x17c
    /// Set once the aim point came close enough to the player while aiming off the target.
    bool mIsAimTargetReached = false;  // 0x188
};
KSYS_CHECK_SIZE_NX150(PriestBossAimBeam, 0x190);

}  // namespace uking::action
