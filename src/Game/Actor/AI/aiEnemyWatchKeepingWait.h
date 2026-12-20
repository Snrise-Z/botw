#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyWatchKeepingWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyWatchKeepingWait, ksys::act::ai::Ai)
public:
    explicit EnemyWatchKeepingWait(const InitArg& arg);
    ~EnemyWatchKeepingWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToStandbyChild();
    void changeToSpin();

    // 0x38: counts down while the stand-by child is active; expires into changeToSpin()
    f32 mSpinTimer{};
    // static_param at offset 0x40
    const int* mIdleCheckMin_s{};
    // static_param at offset 0x48
    const int* mIdleCheckMax_s{};
    // static_param at offset 0x50
    const int* mIdlePer_s{};
    // map_unit_param at offset 0x58
    const float* mRotAngle_m{};
    // map_unit_param at offset 0x60
    const float* mWaitTime_m{};
    // 0x68: counts down while the stand-by child is active
    f32 mIdleTimer{};
    // 0x6c: duration of the next idle, in frames
    s32 mIdleFrames{};
    // 0x70: delay before the next idle check, in frames; also the chance in percent that an
    // idle starts when the check passes
    s32 mIdlePeriod{};
    // 0x74: set when the random idle check passed and the idle should start
    bool mStartIdle{};
    // 0x78: counts down while the stand-by child is active; expires into the slacking child
    f32 mIdleWaitTimer{};
    // 0x7c: direction of the spin; negated every time the spin step counter wraps around
    s8 mSpinDir{1};
    // 0x7d: spin step counter; counts through one swing before it wraps around
    u8 mSpinStep{};
    // 0x7e: set once the idle has started
    bool mHasStartedIdle{};
};
KSYS_CHECK_SIZE_NX150(EnemyWatchKeepingWait, 0x80);

}  // namespace uking::ai
