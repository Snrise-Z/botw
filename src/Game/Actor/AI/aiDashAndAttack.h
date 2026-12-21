#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DashAndAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DashAndAttack, ksys::act::ai::Ai)
public:
    explicit DashAndAttack(const InitArg& arg);
    ~DashAndAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Computes the position to dash to, offset sideways from the target by OffsetLR. The result is
    /// only written to @a out when the nav mesh line of sight towards it is clear.
    [[gnu::noinline]] void isDashPathClear(sead::Vector3f* out);

    /// Returns whether the actor and the target will be within weapon range of each other after
    /// AttackFrame frames if they keep moving with their current velocity.
    [[gnu::noinline]] bool willReachTargetWithinAttackRange();
    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const int* mAttackFrame_s{};
    // static_param at offset 0x48
    const float* mOffsetLR_s{};
    // static_param at offset 0x50
    const float* mAttackRange_s{};
    // static_param at offset 0x58
    const float* mTiredAngle_s{};
    // static_param at offset 0x60
    const float* mTargetSpeedClampMax_s{};
    // static_param at offset 0x68
    const bool* mIsAbleSkipNear_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x78
    sead::Vector3f* mTargetVel_d{};
};

}  // namespace uking::ai
