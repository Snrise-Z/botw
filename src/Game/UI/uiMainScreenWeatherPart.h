#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// Maps a weather type to the frame the forecast icon animation should be stopped at.
struct WeatherForecastValue {
    u8 weather_type;  // 0x00
    u8 _1[3];         // 0x01
    f32 frame;        // 0x04
};
KSYS_CHECK_SIZE_NX150(WeatherForecastValue, 0x8);

/// Table of forecast icon frames, one entry per weather type.
struct WeatherForecastTable {
    u32 _0;                               // 0x00
    u32 mVersion;                         // 0x04
    s32 mCount;                           // 0x08
    u32 _c;                               // 0x0c
    const WeatherForecastValue* mValues;  // 0x10
};

/// Returns the display text for the given weather type.
const char* getWeatherTypeEnumText(u32 weather_type);

/// The weather (current conditions and five-day forecast) part of the main screen.
class MainScreenWeatherPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit MainScreenWeatherPart(eui::LayoutEx* owner);
    ~MainScreenWeatherPart() override;

    virtual void init();
    virtual void update();

    void onOpenStart() override;
    virtual void onScreenOpenStart();
    virtual void onScreenCloseStart();

    /// Resets the part to the weather state and starts the matching animations.
    void applyWeatherStateAndAnims();

    /// Returns true if every forecast icon animation is already stopped at its target frame.
    bool isForecastIconsUpToDate();

    /// Applies the forecast icon animations. When `immediate` is true the icons are set instantly.
    void applyForecastIcons(bool immediate);

    /// Returns true if the climate or weather changed enough to require reloading the icons.
    bool updateWeatherChanged();

    virtual void stateWaitEnter();
    virtual void stateWaitExec();
    virtual void stateWaitExit();
    virtual bool stateWaitReceiveMessage(const ksys::Message& message);

    virtual void stateReloadEnter();
    virtual void stateReloadExec();
    virtual void stateReloadExit();
    virtual bool stateReloadReceiveMessage(const ksys::Message& message);

private:
    eui::Animator* mScrollAnimator = nullptr;          // 0x130
    eui::Animator* mReloadAnimator = nullptr;          // 0x138
    eui::Animator* mNextAnimator = nullptr;            // 0x140
    eui::Animator* mOffAnimator = nullptr;             // 0x148
    eui::Animator* mCurrentWeatherAnimator = nullptr;  // 0x150
    eui::Animator* mForecastAnimators[5];              // 0x158

    s32 mClimate = -1;        // 0x180
    s32 mPrevClimate = 0;     // 0x184
    u8 mWeatherType = 0;      // 0x188
    u8 mPrevWeatherType = 0;  // 0x189
    u8 mIsRaining = 0;        // 0x18a
    u8 mWasRaining = 0;       // 0x18b
};
KSYS_CHECK_SIZE_NX150(MainScreenWeatherPart, 0x190);

}  // namespace uking::ui
