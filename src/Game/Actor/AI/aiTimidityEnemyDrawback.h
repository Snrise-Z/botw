#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TimidityEnemyDrawback : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TimidityEnemyDrawback, ksys::act::ai::Ai)
public:
    explicit TimidityEnemyDrawback(const InitArg& arg);
    ~TimidityEnemyDrawback() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Returns whether the enemy target is outside the lost-range cone, or whether the view to it
    /// is obstructed.
    [[gnu::noinline]] bool isTargetOutOfRangeOrOccluded() const;

    // static_param at offset 0x38
    const float* mEscapeDist_s{};
    // static_param at offset 0x40
    const float* mEscapeDistFromHome_s{};
    // static_param at offset 0x48
    const float* mLostRange_s{};
    // static_param at offset 0x50
    const float* mLostVMin_s{};
    // static_param at offset 0x58
    const float* mLostVMax_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // 0x68
    f32 mTimer{};
    // 0x6c
    s32 mTimerMin{};
    // 0x70
    s32 mTimerMax{};
    /// Set when the "逃走" child ends while the target is still within EscapeDist. It allows the
    /// "発狂" child to return to "逃走" once the enemy is close to its home position again.
    // 0x74
    bool mPanickedFromEscape{};
};

KSYS_CHECK_SIZE_NX150(TimidityEnemyDrawback, 0x78);

}  // namespace uking::ai
