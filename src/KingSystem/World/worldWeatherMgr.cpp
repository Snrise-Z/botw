#include "KingSystem/World/worldWeatherMgr.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

WeatherType WeatherMgr::rollNewWeather(Climate climate) {
    auto* wm = Manager::instance();
    int random = sead::GlobalRandom::instance()->getU32(99);
    WeatherType weather = [&] {
        const std::pair<WeatherType, int> rates[] = {
            {WeatherType::Bluesky, wm->getWeatherBlueskyRate(climate) - 1},
            {WeatherType::Cloudy, wm->getWeatherCloudyRate(climate)},
            {WeatherType::Rain, wm->getWeatherRainRate(climate)},
            {WeatherType::HeavyRain, wm->getWeatherHeavyRainRate(climate)},
        };
        for (auto [type, rate] : rates) {
            if (random <= rate)
                return type;
            random -= rate;
        }
        return WeatherType::ThunderRain;
    }();

    if (wm->getEnvMgr()->isWaterRelicRainOn(climate))
        weather = WeatherType::Bluesky;

    bool plateau_done = false;
    auto glider_handle = Manager::instance()->getTimeMgr()->isGetPlayerStole2Flag();
    if (glider_handle != gdt::InvalidHandle) {
        gdt::Manager::instance()->getBool(glider_handle, &plateau_done, true);
    }

    if (plateau_done || weather == WeatherType::Bluesky || weather == WeatherType::Cloudy)
        return weather;
    return WeatherType::Bluesky;
}

WeatherType WeatherMgr::getWeather() const {
    return mWeather;
}

// NON_MATCHING: the same fields are initialised as in the original, but the compiler merges the
// mWeather/mWeather2/mWeatherTable zeroing into a single 0x28/0x16a memset where the original emits
// a 2-byte store plus a 0x2a/0x168 memset, and schedules the remaining stores differently.
WeatherMgr::WeatherMgr() {
    _20 = false;
    _24 = 1.0f;

    mWeather = WeatherType::Bluesky;
    mWeather2 = WeatherType::Bluesky;

    for (int i = 0; i < int(NumClimates); ++i) {
        for (int j = 0; j < int(NumWeatherCycles) * 6; ++j)
            mWeatherTable[i][j] = WeatherType::Bluesky;
    }

    for (int i = 0; i < int(NumClimates); ++i) {
        mClimateWeather[i] = 0;
        mClimateWeather2[i] = 0;
        mClimateWeather3[i] = 0;
    }

    for (int i = 0; i < 6; ++i)
        mCurrentWeathers[i] = WeatherType::Bluesky;

    _28c = 0.0f;
    _290 = 0.0f;
    _294 = 0.0f;
    _298 = 0;
    _29c = 0;
    _2a0 = 0;
    _2a4 = 0;
    _2a8 = 0;
    _2ac = 0;
    _2b0 = 1.0f;
    _2b4 = 0;
    _2c4 = 0;
    _2c8 = 0;
    _2cc = 0;
    _2d0 = 0;
    _2d4 = 0;
    _2d8 = 0;
    _2dc = 0.0f;
    _2e0 = 0;
    _2e4 = 0;
    _2e8 = 0;
    _2ec = 0.0f;
    _2f0 = 0;
    _2f4 = 0;
    _2f8 = 0;
    _2fc = 0;
    _300 = 0;
    _304 = 0.0f;
    _308 = 0;
    _30c = 600.0f;
    _310 = 0.02f;
    _314 = 1;
    mTimeDivision = 0;
    mWeekDay = 0;
    _320 = 0;
    _324 = 0;
    _328 = 0;
    _32c = 0;
    _330 = 0;
    _334 = 0;
    _338 = 0;
    _33c = 0;
    _340 = 0;
    _344 = 0;
    _348 = 0;
    _34c = 0;
    _350 = 0;
    _354 = 10;
    _358 = 8;
    _35c = 0;
    _360 = 0;
    _364 = 0;
    _368 = 0;
    _36c = 0;
    _370 = 0;
    _374 = 0;
    _378 = 0xff;
    _37c = 5;
    _380 = 0;
    _384 = 0;
    _388 = 100;
    _38c = 75;
    mWeatherState = 0;
    _391 = 0;
    _392 = 0xff;
    _393 = 0;
    _394 = 0;
    _395 = 0;
}

WeatherMgr::~WeatherMgr() = default;

void WeatherMgr::onUnload() {}

bool WeatherMgr::isExposureZero() {
    auto* mgr = Manager::instance();
    if (!mgr)
        return false;
    auto* env_mgr = mgr->getEnvMgr();
    if (!env_mgr)
        return false;
    return env_mgr->getExposure() == 0.0f;
}

// NON_MATCHING: identical shift/roll logic, but the compiler schedules the register moves around
// the rollNewWeather calls differently.
void WeatherMgr::calcNewWeathers() {
    auto* mgr = Manager::instance();
    if (mgr->getStageType() == StageType::OpenWorldTest)
        return;

    for (int i = 0; i < int(NumClimates); ++i) {
        for (int j = 0; j < int(NumWeatherCycles) * 6 - 6; ++j)
            mWeatherTable[i][j] = mWeatherTable[i][j + 6];
        for (int j = int(NumWeatherCycles) * 6 - 6; j < int(NumWeatherCycles) * 6; ++j)
            mWeatherTable[i][j] = rollNewWeather(Climate(i));
    }

    x_0();
}

// NON_MATCHING: identical arithmetic, but the compiler allocates registers differently.
void WeatherMgr::rerollClimateWindPowers() {
    auto* mgr = Manager::instance();
    auto* random = sead::GlobalRandom::instance();

    f32 value = random->getF32();
    f32 rate = 0.8f;
    if (!mgr->getTimeMgr()->isFindDungeonActivated()) {
        value = random->getF32();
        rate = 0.4666f;
    }

    value = value * rate + 0.2f;

    for (int i = 0; i < int(NumClimates); ++i)
        mgr->mWorldInfo.mClimates[i].WindPowerMultiplier = value;
}

}  // namespace ksys::world
