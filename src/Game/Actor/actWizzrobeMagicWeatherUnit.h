#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actAITreeVariableBase.h"

namespace ksys::act {
class Actor;
}

namespace uking {

class WizzrobeMagicWeatherUnit;

namespace act {
/// Starts the weather magic summoned by @a unit, using @a magic_weather_type as its climate.
void startWizzrobeWeatherMagic(WizzrobeMagicWeatherUnit* unit, s32 magic_weather_type);
}  // namespace act

/// The AI tree variable shared by a Wizzrobe's AIs to control the weather magic it summons.
class WizzrobeMagicWeatherUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(WizzrobeMagicWeatherUnit, AITreeVariableBase)
public:
    explicit WizzrobeMagicWeatherUnit(ksys::act::Actor* actor);
    virtual ~WizzrobeMagicWeatherUnit() = default;

    /// What an AI has asked the unit to do.
    enum class RequestState : s32 {
        /// Nothing was requested; the unit is idle.
        None = 0,
        /// The weather magic is being prepared (the unit's own animation sets it up).
        Prepare = 1,
        /// The weather magic is being stopped.
        Stop = 2,
    };

    /// Initialises the unit with the animation names to play and the index of the magic target.
    void init(const sead::SafeString& start_as_name, const sead::SafeString& stop_as_name,
              s32 magic_target_idx);
    void update();
    void stop();

    enum class AnimationState : s32 {
        Idle,
        Started,
        Stopping,
    };

    AnimationState mAnimationState = AnimationState::Idle;
    /// The request the unit is currently acting on.
    // 0x0c
    RequestState mRequestState = RequestState::None;
    /// Set while the weather magic requested for the unit's actor is active.
    // 0x10
    bool mIsRequestActive = false;
    // 0x14: the MagicWeatherType of the weather to summon.
    s32 mMagicWeatherType = 0;

private:
    s32 mMagicTargetIdx = 0;
    sead::FixedSafeString<64> mStartASName;
    sead::FixedSafeString<64> mStopASName;
    ksys::act::Actor* mActor;
};
KSYS_CHECK_SIZE_NX150(WizzrobeMagicWeatherUnit, 0xd8);

}  // namespace uking
