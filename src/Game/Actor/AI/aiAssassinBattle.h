#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AssassinBattle, ksys::act::ai::Ai)
public:
    explicit AssassinBattle(const InitArg& arg);
    ~AssassinBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Changes to the child that approaches the target in a straight line.
    void changeToStraightApproach();

    /// Returns whether the actor is outside the leash and the target is toward the actor's home
    /// position, in which case the battle has to be abandoned.
    bool isOutsideLeashAndTargetTowardHome() const;

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const int* mTiredTime_s{};
    // static_param at offset 0x48
    const float* mWarpDist_s{};
    // static_param at offset 0x50
    const float* mBattleBaseDist_s{};
    // static_param at offset 0x58
    const float* mFirstAttackResetDist_s{};
    // static_param at offset 0x60
    const float* mBattleDistOutDist_s{};
    // static_param at offset 0x68
    const float* mFirstAttackAngle_s{};
    // static_param at offset 0x70
    const float* mTiredDist_s{};
    // static_param at offset 0x78
    const float* mFirstAttackDist_s{};
    // static_param at offset 0x80
    const float* mNearTiredOffset_s{};
    // map_unit_param at offset 0x88
    const float* mTerritoryArea_m{};
    // 0x90
    f32 mTiredTimer{};
    // 0x94
    s32 mTiredTimerMin{};
    // 0x98
    s32 mTiredTimerMax{};
    /// Set once the opening attack (速攻) has been used; cleared again once the target leaves
    /// FirstAttackResetDist.
    // 0x9c
    bool mFirstAttackUsed{};
    /// Whether the actor or its target is inside an area that auto placement must avoid.
    // 0x9d
    bool mIsNonAutoPlacementArea{};
    /// Whether the target is too far away from the nav mesh for the actor to reach it directly.
    // 0x9e
    bool mIsTargetOffNavMesh{};
};
KSYS_CHECK_SIZE_NX150(AssassinBattle, 0xa0);

}  // namespace uking::ai
