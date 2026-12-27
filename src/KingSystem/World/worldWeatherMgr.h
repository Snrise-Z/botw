#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldDefines.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::world {

constexpr u32 NumWeatherCycles = 3;

// TODO
class WeatherMgr : public Job {
    SEAD_RTTI_OVERRIDE(WeatherMgr, Job)
public:
    WeatherMgr();
    ~WeatherMgr() override;

    JobType getType() const override { return JobType::Weather; }

    void reset();
    void onUnload();
    static void rerollClimateWindDirections();
    void rerollClimateWindPowers();

    void setRainSplashRatio(float ratio) {
        mRainIntensityOverrideTimer = 1;
        mRainIntensityOverride = static_cast<s32>(ratio);
    }
    void updateRainIntensityOverrideTimer();

    static bool isExposureZero();
    void loadInfo();
    WeatherType rollNewWeather(Climate climate);
    bool isGetPlayerStole2() const;

    /// Packs the weather table into the climateWeather arrays and saves them to game data.
    void saveClimateWeather();
    void calcNewWeathers();

    /// Builds the current weather forecast (mCurrentWeathers) from the weather table for the
    /// current climate and time of day. (0x71010ead50, not decompiled yet.)
    void calcForecastWeather();

    /// Updates the far-lightning position and state. (0x71010ec92c, not decompiled yet.)
    void calcLightning();

    void updateLightningRequestTimers();
    void updateLightningDirection(const sead::Vector3f& target);
    void emitFarLightning();
    void notifyLightningTargetChanged();
    void requestLightningCountdownReset();
    void setLightningStrikeTimer(s32 frames);
    s32 getLightningStrikeTimer() const;

    /// Refreshes an effect requested by a weather tag or the environment manager.
    void setWeatherEffect(s32 type);

    WeatherType getWeather() const;
    WeatherType getWeather2() const { return mWeather2; }
    bool isRaining() const;
    bool isSnowing() const;
    bool isBelowFreezing() const;

    /// Today's six four-hour intervals start at 04:00 and end with the midnight slot.
    template <s32 Interval>
    WeatherType getClimateWeather(Climate climate) const;

    /// Negative indices use the first slot; indices past the forecast return clear skies.
    WeatherType getForecastWeather(s32 index) const;
    /// Identifies the active forecast override, not the weather displayed in the first slot.
    u8 getWeatherState() const;
    /// Progress through the current four-hour forecast interval.
    f32 getTime() const;

private:
    static sead::Vector3f calcFarLightningPosition(f32 distance, f32 angle_offset);
    bool isLightningStrikePending() const { return mLightningActive && mLightningMode == 3; }

protected:
    void calc_() override;
    void init_(sead::Heap* heap) override {}

public:
    u8 mIsWeatherEffectEnabled;  // 0x20
    u8 _21[0x24 - 0x21];         // 0x21
    float mWeatherStrength;      // 0x24

    WeatherType mWeather;   // 0x28
    WeatherType mWeather2;  // 0x29

    WeatherType mWeatherTable[NumClimates][NumWeatherCycles * 6];  // 0x2a
    u8 _192[0x194 - 0x192];                                        // 0x192

    s32 mClimateWeather[NumClimates];   // 0x194
    s32 mClimateWeather2[NumClimates];  // 0x1e4
    s32 mClimateWeather3[NumClimates];  // 0x234

    sead::SafeArray<WeatherType, 6> mCurrentWeathers;
    u8 _28a[0x28c - 0x28a];           // 0x28a

    // Weather blending parameters. They are reset by loadInfo; no decompiled function reads them
    // yet.
    float mWeatherBlendRate0;  // 0x28c
    float mWeatherBlendRate1;  // 0x290
    float mWeatherBlendRate2;  // 0x294
    u32 mWeatherBlendRate3;    // 0x298
    u32 mWeatherBlendTimer0;   // 0x29c
    u32 mWeatherBlendTimer1;   // 0x2a0
    u32 mWeatherBlendTimer2;   // 0x2a4
    u32 mWeatherBlendTimer3;   // 0x2a8

    // Far-lightning effect state (the "thunder" part of the sky/weather system).
    sead::Vector3f mLightningDir;   // 0x2ac
    sead::Vector3f mLightningPos;   // 0x2b8
    sead::Vector3f mLightningPos2;  // 0x2c4

    float mRainRatio;             // 0x2d0
    float mRainIntensity;         // 0x2d4
    float mSnowIntensity;         // 0x2d8
    float mEffectValue0;          // 0x2dc
    float mEffectValue1;          // 0x2e0
    float mEffectValue2;          // 0x2e4
    float mEffectValue3;          // 0x2e8
    float mEffectValue4;          // 0x2ec
    float mEffectValue5;          // 0x2f0
    float mEffectValue6;          // 0x2f4
    float mEffectValue7;          // 0x2f8
    float mEffectValue8;          // 0x2fc
    float mLightningFade;         // 0x300
    float mLightningFadeMax;      // 0x304
    u32 mLightningFadeMin;        // 0x308
    float mLightningTimeout;      // 0x30c
    float mWeatherBlendMaxDelta;  // 0x310
    s32 mRainIntensityOverride;   // 0x314
    s32 mTimeDivision;            // 0x318
    u32 mWeekDay;                 // 0x31c
    u32 mLightningMode;           // 0x320
    s32 mLightningTimer;          // 0x324
    s32 mLightningTimerMax;       // 0x328
    u32 mEffectTimer0;            // 0x32c
    u32 mEffectTimer1;            // 0x330
    u32 mEffectTimer2;            // 0x334
    u32 mEffectTimer3;            // 0x338
    u32 mEffectTimer4;            // 0x33c
    u32 mEffectTimer5;            // 0x340
    u32 mEffectTimer6;            // 0x344
    u32 mEffectTimer7;            // 0x348
    u32 mEffectTimer8;            // 0x34c
    u32 mEffectTimer9;            // 0x350
    s32 mLightningDuration0;      // 0x354
    s32 mLightningDuration1;      // 0x358
    u32 mLightningState;          // 0x35c
    u32 mLightningStateTimer;     // 0x360
    u32 mLightningPosTimer;       // 0x364
    u32 mLightningTimerDone;      // 0x368
    u32 mBluffThunderOffTimer;    // 0x36c
    u32 mLightningTargetChangeTimer;
    u32 mLightningCountdownResetTimer;
    u32 mLastHour;                // 0x378
    u32 mBlueskyRainRate;         // 0x37c
    u32 mRainIntensityOverrideTimer;
    u32 mLightningWeatherType;    // 0x384
    s32 mLightningChance0;        // 0x388
    s32 mLightningChance1;        // 0x38c
    u8 mWeatherState;             // 0x390
    u8 mLightningActive;          // 0x391
    u8 mLightningPrevWeather;     // 0x392
    u8 mBlueskyRainFlag;          // 0x393
    u8 mLightningInEvent;         // 0x394
    u8 mLightningToggle;          // 0x395
    u8 _396[0x398 - 0x396];       // 0x396
};
KSYS_CHECK_SIZE_NX150(WeatherMgr, 0x398);

}  // namespace ksys::world
