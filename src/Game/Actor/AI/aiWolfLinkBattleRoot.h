#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class WolfLink;
}

namespace uking::ai {

class WolfLinkBattleRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WolfLinkBattleRoot, ksys::act::ai::Ai)
public:
    explicit WolfLinkBattleRoot(const InitArg& arg);
    ~WolfLinkBattleRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Switches to the battle ready child once the current child has finished or failed.
    /// @returns whether the current child is still running, in which case nothing was changed
    bool changeToBattleReadyChild();

    /// @returns whether Wolf Link is allowed to attack its current target.
    bool isTargetEngageable();

protected:
    // static_param at offset 0x38
    const float* mAttackIntiationRange_s{};
    // static_param at offset 0x40
    const float* mChanceToBarkOnAttackFail_s{};
    // static_param at offset 0x48
    const bool* mUseChainAttack_s{};
    // dynamic_param at offset 0x50
    float* mKeepTargetRange_d{};

    /// Squared attack initiation range; -1 when the parameter is missing.
    // 0x58
    f32 mAttackIntiationRangeSq = -1.0f;
    /// Chance to bark that has been accumulated while the target was restricted.
    // 0x5c
    f32 mBarkChance = 0.0f;
    // 0x60
    uking::act::WolfLink* mWolfLink{};
    /// Set while Wolf Link's battle wall hit timer (timer index 15) is running.
    // 0x68
    bool mIsBattleWallHitTimerRunning{};
    /// Set while Wolf Link's lost target timer (timer index 7) is running.
    // 0x69
    bool mIsLostTargetTimerRunning{};
};
KSYS_CHECK_SIZE_NX150(WolfLinkBattleRoot, 0x70);

/// Updates the Wolf Link's target and the timers related to it.
/// @returns whether the battle should continue
/// The body (0x7100601f84) has not been decompiled yet; only its signature is known.
bool updateWolfLinkBattleTarget(WolfLinkBattleRoot* ai);

/// @returns whether Wolf Link is able to start a chain attack
/// The body (0x7100602e40) has not been decompiled yet; only its signature is known.
bool canWolfLinkChainAttack(WolfLinkBattleRoot* ai);

/// @returns whether Wolf Link's enemy target is reachable on the ground
/// The body (0x71006030bc) has not been decompiled yet; only its signature is known.
bool isEnemyTargetReachableOnGround(WolfLinkBattleRoot* ai);

}  // namespace uking::ai
