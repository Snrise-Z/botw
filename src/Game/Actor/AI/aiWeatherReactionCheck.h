#pragma once

#include <prim/seadTypedBitFlag.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Reacts to the weather by switching to the rain or snow child after a random delay.
class WeatherReactionCheck : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WeatherReactionCheck, ksys::act::ai::Ai)
public:
    explicit WeatherReactionCheck(const InitArg& arg);
    ~WeatherReactionCheck() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Arms mTimer with a random delay when the weather just changed to rain or snow. Does nothing
    /// while a delay is already running.
    void startReactionTimerMaybe();

    // static_param at offset 0x38
    const int* mRandTime_s{};
    // static_param at offset 0x40
    const bool* mIsReactionRain_s{};
    // static_param at offset 0x48
    const bool* mIsReactionSnow_s{};
    // static_param at offset 0x50
    const bool* mIsReturnNormal_s{};
    // static_param at offset 0x58
    const bool* mIsForceChangeable_s{};

    enum class Flag : u8 {
        /// A reaction delay is running: set once a rain or snow reaction has been armed and
        /// cleared when the reaction is applied or when the action is left.
        IsReactionPending = 1,
    };
    /* 0x60 */ sead::TypedBitFlag<Flag> mFlags{};
    // Remaining delay until the reaction is applied, in frames.
    /* 0x64 */ f32 mTimer{};
};
KSYS_CHECK_SIZE_NX150(WeatherReactionCheck, 0x68);

}  // namespace uking::ai
