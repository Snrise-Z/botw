#pragma once

#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldDefines.h"
#include "KingSystem/World/worldJob.h"

/// Undecompiled free function at 0x71010eb5e8 (name is a placeholder); rerolls the wind power
/// multiplier of every climate.
void climateStuff();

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
    void rerollClimateWindPowers();

    void setRainSplashRatio(float ratio) {
        mUseDebugRainIntensity = 1;
        mDebugRainIntensity = static_cast<s32>(ratio);
    }

    static bool isExposureZero();
    void loadInfo();
    WeatherType rollNewWeather(Climate climate);
    bool isGetPlayerStole2() const;
    bool x_0();
    void calcNewWeathers();
    void calc_x();
    void calc_x_0();

    /// Applies the weather effect of the given type.
    /// The body (0x71010ec8b8) has not been decompiled yet; only its signature is known.
    void setWeatherEffect(s32 type);

    WeatherType getWeather() const;
    WeatherType getWeather2() const { return mWeather2; }

    // TODO names: useful accessors used by the main screen weather part. Only getTime already
    // matches its function-list row; getForecastWeather, isBelowFreezing and getWeatherState are
    // still listed there under the placeholder names x_6, x_7 and x_8.
    WeatherType getForecastWeather(s32 index) const;  // 0x71010eb400
    bool isBelowFreezing() const;                     // 0x71010ec850
    WeatherType getWeatherState() const;              // 0x71010ebbf8
    f32 getTime() const;                              // 0x71010ebae0

protected:
    void calc_() override;
    void init_(sead::Heap* heap) override {}

public:
    u8 _20;                  // 0x20
    u8 _21[0x24 - 0x21];     // 0x21
    float mWeatherStrength;  // 0x24

    WeatherType mWeather;   // 0x28
    WeatherType mWeather2;  // 0x29

    WeatherType mWeatherTable[NumClimates][NumWeatherCycles * 6];  // 0x2a
    u8 _192[0x194 - 0x192];                                        // 0x192

    s32 mClimateWeather[NumClimates];   // 0x194
    s32 mClimateWeather2[NumClimates];  // 0x1e4
    s32 mClimateWeather3[NumClimates];  // 0x234

    WeatherType mCurrentWeathers[6];  // 0x284
    u8 _28a[0x28c - 0x28a];           // 0x28a

    float _28c;                   // 0x28c
    float _290;                   // 0x290
    float _294;                   // 0x294
    u32 _298;                     // 0x298
    u32 _29c;                     // 0x29c
    u32 _2a0;                     // 0x2a0
    u32 _2a4;                     // 0x2a4
    u32 _2a8;                     // 0x2a8
    u32 _2ac;                     // 0x2ac
    float _2b0;                   // 0x2b0
    u32 _2b4;                     // 0x2b4
    u32 _2b8;                     // 0x2b8
    u32 _2bc;                     // 0x2bc
    u32 _2c0;                     // 0x2c0
    u32 _2c4;                     // 0x2c4
    u32 _2c8;                     // 0x2c8
    u32 _2cc;                     // 0x2cc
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
    u32 _300;                     // 0x300
    float _304;                   // 0x304
    u32 _308;                     // 0x308
    float _30c;                   // 0x30c
    float mWeatherBlendMaxDelta;  // 0x310
    s32 mDebugRainIntensity;      // 0x314
    s32 mTimeDivision;            // 0x318
    u32 mWeekDay;                 // 0x31c
    u32 _320;                     // 0x320
    u32 _324;                     // 0x324
    u32 _328;                     // 0x328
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
    s32 _354;                     // 0x354
    s32 _358;                     // 0x358
    u32 _35c;                     // 0x35c
    u32 _360;                     // 0x360
    u32 _364;                     // 0x364
    u32 _368;                     // 0x368
    u32 mBluffThunderOffTimer;    // 0x36c
    u32 _370;                     // 0x370
    u32 _374;                     // 0x374
    u32 mLastHour;                // 0x378
    u32 mBlueskyRainRate;         // 0x37c
    u32 mUseDebugRainIntensity;   // 0x380
    u32 _384;                     // 0x384
    s32 _388;                     // 0x388
    s32 _38c;                     // 0x38c
    u8 mWeatherState;             // 0x390
    u8 _391;                      // 0x391
    u8 _392;                      // 0x392
    u8 mBlueskyRainFlag;          // 0x393
    u8 _394;                      // 0x394
    u8 _395;                      // 0x395
    u8 _396[0x398 - 0x396];       // 0x396
};
KSYS_CHECK_SIZE_NX150(WeatherMgr, 0x398);

}  // namespace ksys::world
