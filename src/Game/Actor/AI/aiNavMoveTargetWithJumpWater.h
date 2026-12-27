#pragma once

#include "Game/Actor/AI/aiNavMoveTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NavMoveTargetWithJumpWater : public NavMoveTarget {
    SEAD_RTTI_OVERRIDE(NavMoveTargetWithJumpWater, NavMoveTarget)
public:
    explicit NavMoveTargetWithJumpWater(const InitArg& arg);
    ~NavMoveTargetWithJumpWater() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isTargetReachable() override;

protected:
    void calc_() override;

    // static_param at offset 0x380
    const float* mJumpDist_s{};
    // static_param at offset 0x388
    const float* mInWaterDepth_s{};
    // static_param at offset 0x390
    const float* mWaterCheckDist_s{};
    // static_param at offset 0x398
    const bool* mIsCheckDamage_s{};

private:
    bool isInDeepWater() const;
    bool shouldJumpAtPos(const sead::Vector3f& pos) const;
    void calcLookAheadPos(sead::Vector3f* out, f32 distance);
    /// Writes the drop from the water surface on success (0x71004ba6e4).
    bool calcWaterSurfaceDrop(f32* drop, const sead::Vector3f& pos) const;
};
KSYS_CHECK_SIZE_NX150(NavMoveTargetWithJumpWater, 0x3a0);

}  // namespace uking::ai
