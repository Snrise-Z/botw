#pragma once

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
    void rerollClimateWindPowers();

    static bool isExposureZero();
    void loadInfo();
    WeatherType rollNewWeather(Climate climate);
    bool x_0();
    void calcNewWeathers();
    void calc_x();
    void calc_x_0();

    WeatherType getWeather() const;
    WeatherType getWeather2() const { return mWeather2; }

protected:
    void calc_() override;
    void init_(sead::Heap* heap) override {}

public:
    u8 _20;               // 0x20
    u8 _21[0x24 - 0x21];  // 0x21
    float _24;            // 0x24

    WeatherType mWeather;   // 0x28
    WeatherType mWeather2;  // 0x29

    WeatherType mWeatherTable[NumClimates][NumWeatherCycles * 6];  // 0x2a
    u8 _192[0x194 - 0x192];                                        // 0x192

    s32 mClimateWeather[NumClimates];   // 0x194
    s32 mClimateWeather2[NumClimates];  // 0x1e4
    s32 mClimateWeather3[NumClimates];  // 0x234

    WeatherType mCurrentWeathers[6];  // 0x284
    u8 _28a[0x28c - 0x28a];           // 0x28a

    float _28c;              // 0x28c
    float _290;              // 0x290
    float _294;              // 0x294
    u32 _298;                // 0x298
    u32 _29c;                // 0x29c
    u32 _2a0;                // 0x2a0
    u32 _2a4;                // 0x2a4
    u32 _2a8;                // 0x2a8
    u32 _2ac;                // 0x2ac
    float _2b0;              // 0x2b0
    u32 _2b4;                // 0x2b4
    u32 _2b8;                // 0x2b8
    u32 _2bc;                // 0x2bc
    u32 _2c0;                // 0x2c0
    u32 _2c4;                // 0x2c4
    u32 _2c8;                // 0x2c8
    u32 _2cc;                // 0x2cc
    float _2d0;              // 0x2d0
    float _2d4;              // 0x2d4
    float _2d8;              // 0x2d8
    float _2dc;              // 0x2dc
    float _2e0;              // 0x2e0
    float _2e4;              // 0x2e4
    float _2e8;              // 0x2e8
    float _2ec;              // 0x2ec
    float _2f0;              // 0x2f0
    float _2f4;              // 0x2f4
    float _2f8;              // 0x2f8
    float _2fc;              // 0x2fc
    u32 _300;                // 0x300
    float _304;              // 0x304
    u32 _308;                // 0x308
    float _30c;              // 0x30c
    float _310;              // 0x310
    u32 _314;                // 0x314
    s32 mTimeDivision;       // 0x318
    u32 mWeekDay;            // 0x31c
    u32 _320;                // 0x320
    u32 _324;                // 0x324
    u32 _328;                // 0x328
    u32 _32c;                // 0x32c
    u32 _330;                // 0x330
    u32 _334;                // 0x334
    u32 _338;                // 0x338
    u32 _33c;                // 0x33c
    u32 _340;                // 0x340
    u32 _344;                // 0x344
    u32 _348;                // 0x348
    u32 _34c;                // 0x34c
    u32 _350;                // 0x350
    s32 _354;                // 0x354
    s32 _358;                // 0x358
    u32 _35c;                // 0x35c
    u32 _360;                // 0x360
    u32 _364;                // 0x364
    u32 _368;                // 0x368
    u32 _36c;                // 0x36c
    u32 _370;                // 0x370
    u32 _374;                // 0x374
    u32 _378;                // 0x378
    s32 _37c;                // 0x37c
    u32 _380;                // 0x380
    u32 _384;                // 0x384
    s32 _388;                // 0x388
    s32 _38c;                // 0x38c
    u8 mWeatherState;        // 0x390
    u8 _391;                 // 0x391
    u8 _392;                 // 0x392
    u8 _393;                 // 0x393
    u8 _394;                 // 0x394
    u8 _395;                 // 0x395
    u8 _396[0x398 - 0x396];  // 0x396
};
KSYS_CHECK_SIZE_NX150(WeatherMgr, 0x398);

}  // namespace ksys::world
