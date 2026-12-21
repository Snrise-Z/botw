#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class BokoblinArrowBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BokoblinArrowBattle, ksys::act::ai::Ai)
public:
    explicit BokoblinArrowBattle(const InitArg& arg);
    // Defined inline so that the destructors of derived classes inline the base destruction,
    // as the original does.
    ~BokoblinArrowBattle() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    /// Switches to the standby child, passing the target position to it.
    void changeToStandby();
    /// Switches to the bow-ready child, passing the adjusted target position to it.
    void changeToBowReadyChild();
    /// Switches to the leave child, passing the target position to it.
    void changeToLeaveChild();

    // static_param at offset 0x38
    const int* mHoldInterval_s{};
    // static_param at offset 0x40
    const int* mHoldIntervalLast_s{};
    // static_param at offset 0x48
    const int* mHoldIntervalRand_s{};
    // static_param at offset 0x50
    const float* mLeaveStartDist_s{};
    // static_param at offset 0x58
    const float* mLeaveEndDist_s{};
    // static_param at offset 0x60
    const int* mLeaveWaitTime_s{};
    // static_param at offset 0x68
    const int* mLeaveTime_s{};
    // static_param at offset 0x70
    const float* mBaseDist_s{};
    // static_param at offset 0x78
    const float* mOutDist_s{};
    // static_param at offset 0x80
    const float* mOutDistVMin_s{};
    // static_param at offset 0x88
    const float* mOutDistVMax_s{};
    // static_param at offset 0x90
    const int* mWeaponIdx_s{};
    // static_param at offset 0x98
    const int* mBlindlyAttackMinNum_s{};
    // static_param at offset 0xa0
    const int* mBlindlyAttackMaxNum_s{};
    // dynamic_param at offset 0xa8
    sead::Vector3f* mTargetPos_d{};
    // static_param at offset 0xb0
    const float* mShootDistRatio_s{};
    // static_param at offset 0xb8
    const bool* mIsEndAfterAttack_s{};
    // static_param at offset 0xc0
    const bool* mIsUpdateNoticeState_s{};

    // 0xc8
    uking::act::IgnoreSmallHitDamageCallback mDamageCallback;
    /// Counts down the interval between two standby phases.
    // 0xf0
    ksys::Timer mHoldTimer{0.0f, 0.0f};
    /// Counts down the time spent in the leave child.
    // 0xfc
    ksys::Timer mLeaveTimer{0.0f, 0.0f};
    /// Counts down the wait time before the leave child is entered.
    // 0x108
    ksys::Timer mLeaveWaitTimer{0.0f, 0.0f};
    /// How many blindly-aimed arrows have been shot since the last reset.
    // 0x114
    s32 mBlindlyAttackCount{};
    /// How many blindly-aimed arrows are shot before the AI gives up.
    // 0x118
    s32 mBlindlyAttackNum{};
    /// The target position with its height adjusted to the enemy's aim point.
    // 0x11c
    sead::Vector3f mTargetPos{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(BokoblinArrowBattle, 0x128);

}  // namespace uking::ai
