#pragma once

#include "Game/Actor/Action/actionLastBossNormalWarp.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LastBossRandomHighWarp : public LastBossNormalWarp {
    SEAD_RTTI_OVERRIDE(LastBossRandomHighWarp, LastBossNormalWarp)
public:
    explicit LastBossRandomHighWarp(const InitArg& arg);
    ~LastBossRandomHighWarp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool shouldSnapWarpPosToGround() override;
    f32 getWarpPosHeightOffset() override;

    /// Rolls whether the next warp goes above the arena, based on the boss's remaining life and
    /// the number of warps since the last reset.
    void rollHighWarpChance();

protected:
    void calc_() override;

    // static_param at offset 0xf8
    const int* mHighPosWarpRate_s{};
    // static_param at offset 0x100
    const int* mRandomRate_s{};
    // static_param at offset 0x108
    const float* mHighOffsetY_s{};
    // static_param at offset 0x110
    const float* mLifeCondition_s{};
    // 0x118: whether the next warp is a high warp
    bool mIsHighPosWarp{};
    // 0x11c: number of warps since the last reset
    s32 mWarpCounter{};
};
KSYS_CHECK_SIZE_NX150(LastBossRandomHighWarp, 0x120);

}  // namespace uking::action
