#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NewRangeSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NewRangeSelect, ksys::act::ai::Ai)
public:
    explicit NewRangeSelect(const InitArg& arg);
    ~NewRangeSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// @return the distance within which the actor considers its target to be near.
    virtual f32 getRangeThreshold();
    /// @return whether the actor should skip the distance check and pick the near child.
    virtual bool shouldForceNear();
    virtual void onSelectNear();
    virtual void onSelectFar();
    virtual f32 getDistance();

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mFarDist_s{};
    // static_param at offset 0x48
    const bool* mIsSelectEveryFrame_s{};
};

}  // namespace uking::ai
