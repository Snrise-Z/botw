#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyRandomRepeatSideStep : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyRandomRepeatSideStep, ksys::act::ai::Ai)
public:
    explicit EnemyRandomRepeatSideStep(const InitArg& arg);
    ~EnemyRandomRepeatSideStep() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void loadParams_() override;

    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    /// Searches for a side step position in front of the actor, either rotated by StepAngle or by
    /// the opposite angle. The position that is found is written to @a out_pos; returns whether one
    /// was found.
    bool findSideStepPos(sead::Vector3f* out_pos);

    // static_param at offset 0x38
    const int* mMinRepeatNum_s{};
    // static_param at offset 0x40
    const int* mMaxRepeatNum_s{};
    // static_param at offset 0x48
    const float* mStepDist_s{};
    // static_param at offset 0x50
    const float* mStepAngle_s{};
    // static_param at offset 0x58
    const int* mWeaponIdx_s{};
    // static_param at offset 0x60
    const float* mBaseDist_s{};
    // static_param at offset 0x68
    const float* mOutDist_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};

    /// Number of side steps left; the AI finishes once it has been spent.
    // 0x78
    s8 mRepeatNum{};
    /// Bounds of the interval between two side steps, reset by enter_ but never read by any
    /// decompiled function.
    // 0x7c
    f32 mStepIntervalMin{};
    // 0x80
    f32 mStepIntervalMax{};
    /// Time left until the next side step, reset by enter_ but never read by any decompiled
    /// function.
    // 0x84
    f32 mStepIntervalTimer = -1.0f;
};

KSYS_CHECK_SIZE_NX150(EnemyRandomRepeatSideStep, 0x88);

}  // namespace uking::ai
