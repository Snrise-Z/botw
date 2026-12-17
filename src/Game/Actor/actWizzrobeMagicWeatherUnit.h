#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/actAITreeVariableBase.h"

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

    void update();
    void stop();

    // 0x08
    s32 _8 = 0;
    /// The request the unit is currently acting on.
    // 0x0c
    RequestState mRequestState = RequestState::None;
    // 0x10
    u8 _10 = 0;
    // 0x14: the MagicWeatherType of the weather to summon.
    s32 mMagicWeatherType = 0;
    // 0x18
    u8 _18[0xd8 - 0x18];
};

}  // namespace uking
