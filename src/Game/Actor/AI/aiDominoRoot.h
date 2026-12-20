#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DominoRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DominoRoot, ksys::act::ai::Ai)
public:
    explicit DominoRoot(const InitArg& arg);
    ~DominoRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Switches to the "倒れる" (fall over) child, passing it the initial linear and angular
    /// velocities of the fall.
    void changeToFallOverChild(const sead::Vector3f& dyn_vel, const sead::Vector3f& dyn_ang_vel);

    // static_param at offset 0x38
    const float* mPointVelTh_s{};
    // static_param at offset 0x40
    const float* mLinearRate_s{};
    // static_param at offset 0x48
    const float* mAngRate_s{};
    // static_param at offset 0x50
    const float* mCheckHeightRate_s{};
    // static_param at offset 0x58
    const float* mFriction_s{};
    // static_param at offset 0x60
    const bool* mIsIgnoreWater_s{};
    // map_unit_param at offset 0x68
    const bool* mIsBreakable_m{};
    // map_unit_param at offset 0x70
    const bool* mEnableToEmitSpEffect_m{};

    /// Height (along the actor's local Y axis) that a contact point has to reach above the
    /// home position before the "DominoHitGnd" effect is emitted.
    /* 0x78 */ f32 mCheckHeight{};
    /// Frames left before the "HitOther" sound and the "DominoHitL" effect may be emitted again.
    /* 0x7c */ s32 mHitCooldown{};
    /// Set once the "DominoHitGnd" effect has been emitted; cleared when the AI is entered.
    /* 0x80 */ bool mHasHitGround{};
};

KSYS_CHECK_SIZE_NX150(DominoRoot, 0x88);

}  // namespace uking::ai
