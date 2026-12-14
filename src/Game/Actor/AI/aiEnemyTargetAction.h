#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyTargetAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyTargetAction, ksys::act::ai::Ai)
public:
    explicit EnemyTargetAction(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// @returns whether the target is in front of the actor, within the configured angle.
    virtual bool isTargetWithinFrontAngle();
    /// @returns whether the target is within reach of the actor's weapon.
    virtual bool isTargetWithinAttackReach();
    /// Adds action-specific parameters to \p params before a child is changed to.
    virtual void addChildActionParams(ksys::act::ai::InlineParamPack* params);

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mActionDist_s{};
    // static_param at offset 0x48
    const float* mActionDir_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(EnemyTargetAction, 0x58);

}  // namespace uking::ai
