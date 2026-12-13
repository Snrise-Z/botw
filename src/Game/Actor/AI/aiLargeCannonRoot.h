#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LargeCannonRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LargeCannonRoot, ksys::act::ai::Ai)
public:
    explicit LargeCannonRoot(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// @returns whether calc_ should be skipped for this frame.
    virtual bool shouldSkipCalc();
    /// @returns whether the player is within the attack range.
    virtual bool isPlayerInAttackRange();
    /// Changes to the "攻撃" (attack) child.
    virtual void changeToAttack();
    /// Handles the player leaving the attack range.
    virtual void onPlayerOutOfRange();
    /// Changes to the wait child once the current child has ended.
    virtual void changeToWaitOnChildEnd();
    /// @returns whether the current child is the "攻撃" (attack) child.
    virtual bool isAttacking();
    /// Changes to the "待機" (wait) child.
    virtual void changeToWait();
    /// @returns the maximum distance at which the player is searched for.
    virtual f32 getSearchMaxDist();

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mSearchMaxDist_s{};
    // static_param at offset 0x40
    const float* mSearchMinDist_s{};
    // static_param at offset 0x48
    const float* mSearchDistMargin_s{};
    // 0x50
    bool mIsLostPlayer{};
    // 0x51
    bool mIsPlayerInAttackRange{};
    // 0x54
    sead::Vector3f mTargetPos;
};
KSYS_CHECK_SIZE_NX150(LargeCannonRoot, 0x60);

}  // namespace uking::ai
