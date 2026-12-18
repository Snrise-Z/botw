#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RangeSelectAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RangeSelectAction, ksys::act::ai::Ai)
public:
    explicit RangeSelectAction(const InitArg& arg);
    ~RangeSelectAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    /// Changes to the child action that corresponds to the distance to the target.
    /// The base implementation does nothing; the concrete range select actions override this.
    virtual void selectActionByDistance() {}
    /// @return the distance between the actor and the target position.
    virtual f32 getDistanceToTargetPos() const;
    /// @return the attack reach of the actor's equipped weapon, or 0 if it has none.
    f32 getWeaponReachDist() const;

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const bool* mIsSelectEveryFrame_s{};
    // static_param at offset 0x48
    const bool* mIsRangeXZ_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
};

}  // namespace uking::ai
