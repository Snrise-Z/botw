#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class PriestBossEyeBeam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PriestBossEyeBeam, ksys::act::ai::Ai)
public:
    explicit PriestBossEyeBeam(const InitArg& arg);
    ~PriestBossEyeBeam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Switches the eye beam AI to its initial state.
    virtual void changeToInitialState();
    /// Returns whether the calc that follows the current one should be skipped, and clears the
    /// flag.
    virtual bool consumeSkipCalcFlag();
    /// Writes the position the beam should aim at for the current frame to @a pos.
    virtual void updateBeamTarget(sead::Vector3f& pos);
    /// Writes the position the beam currently aims at to @a out.
    virtual void getBeamTargetPos(sead::Vector3f* out) const;
    /// Makes the boss look at @a pos.
    virtual void setLookTargetPos(const sead::Vector3f& pos);
    /// Returns whether the line of sight between @a start and @a end is blocked.
    virtual bool isLineOfSightBlocked(const sead::Vector3f& start, const sead::Vector3f& end);
    /// Returns whether the target is inside the aim cone of the eye @a mtx: @a angle is the limit
    /// of the vertical deviation and @a max_angle the limit of the horizontal deviation.
    virtual bool isTargetInAimAngle(const sead::Matrix34f& mtx, const sead::Vector3f& target_pos,
                                    f32 angle, f32 max_angle);
    /// Tells the beam actor that the beam has stopped.
    virtual void sendBeamStopMessage();
    virtual void changeToAim(const sead::Vector3f& pos);
    virtual void changeToCharge();
    virtual void changeToFire(const sead::Vector3f& pos);
    virtual void changeToWait();
    /// Returns the name of the beam actor this AI shoots.
    virtual sead::SafeString getBeamName() const;

protected:
    // static_param at offset 0x38
    const int* mAtMinDamage_s{};
    // static_param at offset 0x40
    const int* mAttackPower_s{};
    // static_param at offset 0x48
    const int* mAttackPowerForPlayer_s{};
    // static_param at offset 0x50
    const int* mShotReviseAngleXU_s{};
    // static_param at offset 0x58
    const int* mShotReviseAngleXD_s{};
    // static_param at offset 0x60
    const int* mShotReviseAngleY_s{};
    // static_param at offset 0x68
    const bool* mIsCreateGuardEffect_s{};
    // static_param at offset 0x70
    const bool* mIsChangeable_s{};
    // static_param at offset 0x78
    const sead::Vector3f* mReflectOffset_s{};
    // static_param at offset 0x80
    const sead::Vector3f* mShotOffset_s{};
    /// Link to the beam actor the AI shoots.
    // 0x88
    ksys::act::BaseProcLink mBeamActorLink;
    /// Name of the parts actor the beam is spawned as.
    // 0x98
    sead::SafeString mBeamActorName;
    /// Set when the next calc should be skipped; see consumeSkipCalcFlag.
    // 0xa8
    bool mSkipCalcFlag = true;
    /// Position the beam currently aims at.
    // 0xac
    sead::Vector3f mBeamTargetPos = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(PriestBossEyeBeam, 0xb8);

}  // namespace uking::ai
