#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class LastBossNormalWarp : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LastBossNormalWarp, ksys::act::ai::Action)
public:
    explicit LastBossNormalWarp(const InitArg& arg);
    ~LastBossNormalWarp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Whether the warp destination should be snapped to the ground.
    virtual bool shouldSnapWarpPosToGround();
    /// Vertical offset applied to the warp destination.
    virtual f32 getWarpPosHeightOffset();

protected:
    void calc_() override;

    /// Samples the ground around #mWarpPos at the radius @a radius and writes the eight sampled
    /// ground positions to @a points.
    void sampleWarpGroundPoints(f32 radius, sead::SafeArray<sead::Vector3f, 8>& points);

    /// Checks the eight ground points sampled around @a center against the region delimited by
    /// the four corners. @a far_idx and @a far_dist receive the index and distance of the point
    /// with the largest distance, @a other_idx and @a other_dist those of the second candidate.
    /// @a no_point_inside is cleared if at least one of the points is inside the region.
    void checkWarpGroundPoints(bool* no_point_inside, s32* far_idx, s32* other_idx, f32* far_dist,
                               f32* other_dist, const sead::Vector3f& center,
                               const sead::Vector3f& corner_xz_max,
                               const sead::Vector3f& corner_xz_min,
                               const sead::Vector3f& corner_y_min,
                               const sead::Vector3f& corner_y_max,
                               const sead::SafeArray<sead::Vector3f, 8>* points);

    // static_param at offset 0x20
    const float* mOffsetLength_s{};
    // static_param at offset 0x28
    const float* mOffsetY_s{};
    // static_param at offset 0x30
    const float* mWarpTime_s{};
    // static_param at offset 0x38
    const float* mCheckShapeRadius_s{};
    // static_param at offset 0x40
    const bool* mIsUseChangePos_s{};
    // static_param at offset 0x48
    const bool* mIsEscapeFromPlayer_s{};
    // static_param at offset 0x50
    const bool* mIsWarpAtGround_s{};
    // static_param at offset 0x58
    const bool* mIsChasePlayer_s{};
    // static_param at offset 0x60
    const bool* mDisableGroundHit_s{};
    // static_param at offset 0x68
    const bool* mDisableAirWallHit_s{};
    // static_param at offset 0x70
    const sead::Vector3f* mChaseDist_s{};
    // static_param at offset 0x78
    const sead::Vector3f* mChaseDistOffset_s{};
    // static_param at offset 0x80
    const sead::Vector3f* mHomePosOffset_s{};
    // dynamic_param at offset 0x88
    bool* mIsReturnHome_d{};
    // dynamic_param at offset 0x90
    bool* mIsForceWarp_d{};
    // dynamic_param at offset 0x98
    bool* mIsPartsActorTgOn_d{};
    // dynamic_param at offset 0xa0
    bool* mIsKeepDisableDraw_d{};
    // dynamic_param at offset 0xa8
    sead::Vector3f* mTargetPos_d{};
    // 0xb0: whether the warp destination is the boss's home position
    bool mIsWarpToHome{};
    // 0xb1: set by enter_ so that the first calc_ after entering the action is skipped
    bool mSkipNextCalc{};
    // 0xb2: whether leave_ already restored the physics state
    bool mIsPhysicsRestored{};
    // 0xb4: the randomized duration of the warp
    f32 mWarpTime{};
    // 0xb8: progress of the warp movement, from 0 to 1
    f32 mWarpProgress{};
    // 0xbc: the destination of the warp
    sead::Vector3f mWarpPos;
    // 0xc8: the warp destination the AI asked for; unlike #mWarpPos it is only replaced when the
    // boss is warped home instead of to the destination
    sead::Vector3f mWarpTargetPos;
    // 0xd4
    ksys::Timer mWarpTimer{0.0f, 0.0f, 0.0f};
    // 0xe0: the offset from #mWarpPos to the final warp position
    sead::Vector3f mWarpOffset;
    // 0xf0
    u64 _f0{};
};
KSYS_CHECK_SIZE_NX150(LastBossNormalWarp, 0xF8);

}  // namespace uking::action
