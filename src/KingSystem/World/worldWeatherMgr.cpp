#include "KingSystem/World/worldWeatherMgr.h"
#include <cmath>
#include <gfx/seadCamera.h>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Graphics/Graphics.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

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

bool WeatherMgr::isGetPlayerStole2() const {
    bool value = false;
    const gdt::FlagHandle handle = Manager::instance()->getTimeMgr()->isGetPlayerStole2Flag();
    if (handle != gdt::InvalidHandle)
        gdt::Manager::instance()->getBool(handle, &value, true);
    return value;
}

WeatherType WeatherMgr::getWeather() const {
    return mWeather;
}

// NON_MATCHING: the same fields are initialised as in the original, but the compiler merges the
// mWeather/mWeather2/mWeatherTable zeroing into a single 0x28/0x16a memset where the original emits
// a 2-byte store plus a 0x2a/0x168 memset, and schedules the remaining stores differently.
WeatherMgr::WeatherMgr() {
    mIsWeatherEffectEnabled = false;
    mWeatherStrength = 1.0f;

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

    mWeatherBlendRate0 = 0.0f;
    mWeatherBlendRate1 = 0.0f;
    mWeatherBlendRate2 = 0.0f;
    mWeatherBlendRate3 = 0;
    mWeatherBlendTimer0 = 0;
    mWeatherBlendTimer1 = 0;
    mWeatherBlendTimer2 = 0;
    mWeatherBlendTimer3 = 0;
    mLightningDir = {0, 1, 0};
    mLightningPos2 = {0, 0, 0};
    mRainRatio = 0;
    mRainIntensity = 0;
    mSnowIntensity = 0;
    mEffectValue0 = 0.0f;
    mEffectValue1 = 0;
    mEffectValue2 = 0;
    mEffectValue3 = 0;
    mEffectValue4 = 0.0f;
    mEffectValue5 = 0;
    mEffectValue6 = 0;
    mEffectValue7 = 0;
    mEffectValue8 = 0;
    mLightningFade = 0.0f;
    mLightningFadeMax = 0.0f;
    mLightningFadeMin = 0;
    mLightningTimeout = 600.0f;
    mWeatherBlendMaxDelta = 0.02f;
    mRainIntensityOverride = 1;
    mTimeDivision = 0;
    mWeekDay = 0;
    mLightningMode = 0;
    mLightningTimer = 0;
    mLightningTimerMax = 0;
    mEffectTimer0 = 0;
    mEffectTimer1 = 0;
    mEffectTimer2 = 0;
    mEffectTimer3 = 0;
    mEffectTimer4 = 0;
    mEffectTimer5 = 0;
    mEffectTimer6 = 0;
    mEffectTimer7 = 0;
    mEffectTimer8 = 0;
    mEffectTimer9 = 0;
    mLightningDuration0 = 10;
    mLightningDuration1 = 8;
    mLightningState = 0;
    mLightningStateTimer = 0;
    mLightningPosTimer = 0;
    mLightningTimerDone = 0;
    mBluffThunderOffTimer = 0;
    mLightningTargetChangeTimer = 0;
    mLightningCountdownResetTimer = 0;
    mLastHour = 0xff;
    mBlueskyRainRate = 5;
    mRainIntensityOverrideTimer = 0;
    mLightningWeatherType = 0;
    mLightningChance0 = 100;
    mLightningChance1 = 75;
    mWeatherState = 0;
    mLightningActive = 0;
    mLightningPrevWeather = 0xff;
    mBlueskyRainFlag = 0;
    mLightningInEvent = 0;
    mLightningToggle = 0;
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

void WeatherMgr::saveClimateWeather() {
    auto* data = gdt::Manager::instance();
    for (int i = 0; i < int(NumClimates); ++i) {
        // One day per flag, with the earliest of the six intervals in the high nibble.
        const auto pack_day = [&](s32& packed, int day) {
            const auto* slots = &mWeatherTable[i][day * 6];
            packed = (u8(slots[0]) & 0xf) << 20;
            for (int j = 1; j < 6; ++j)
                packed |= (u8(slots[j]) & 0xf) << ((5 - j) * 4);
        };
        pack_day(mClimateWeather[i], 0);
        pack_day(mClimateWeather2[i], 1);
        pack_day(mClimateWeather3[i], 2);

        data->setS32NoCheck(mClimateWeather[i], "climateWeather", i);
        data->setS32NoCheck(mClimateWeather2[i], "climateWeather2", i);
        data->setS32NoCheck(mClimateWeather3[i], "climateWeather3", i);
    }
}

WeatherType WeatherMgr::getForecastWeather(s32 index) const {
    if (index >= mCurrentWeathers.size())
        return WeatherType::Bluesky;
    return mCurrentWeathers[index];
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

    saveClimateWeather();
}

void WeatherMgr::rerollClimateWindDirections() {
    auto* mgr = Manager::instance();
    const u32 direction = sead::GlobalRandom::instance()->getU32(7);
    for (int i = 0; i < int(NumClimates); ++i)
        mgr->mWorldInfo.mClimates[i].WindDirectionType = direction;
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

f32 WeatherMgr::getTime() const {
    const f32 time = Manager::instance()->getTimeMgr()->getTime();
    if (time >= 60.0f && time < 120.0f)
        return (time - 60.0f) / 60.0f;
    if (time >= 120.0f && time < 180.0f)
        return (time - 120.0f) / 60.0f;
    if (time >= 180.0f && time < 240.0f)
        return (time - 180.0f) / 60.0f;
    if (time >= 240.0f && time < 300.0f)
        return (time - 240.0f) / 60.0f;
    if (time >= 300.0f && time < 360.0f)
        return (time - 300.0f) / 60.0f;
    return time / 60.0f;
}

u8 WeatherMgr::getWeatherState() const {
    return mWeatherState;
}

// NON_MATCHING: the compiler schedules the effect lerps and timer decrements differently and
// materialises some constants from the literal pool instead of with immediates.
void WeatherMgr::calc_() {
    Manager* mgr = Manager::instance();

    switch (mgr->getStageType()) {
    default: {
        const u8 day_of_week = mgr->getTimeMgr()->getNumberOfDays() % 7;
        if (day_of_week == mWeekDay)
            return;
        mWeekDay = day_of_week;
        calcNewWeathers();
        return;
    }
    case StageType::OpenWorld:
    case StageType::OpenWorldTest:
    case StageType::MainFieldDungeon:
        break;
    }

    WeatherType new_weather = mgr->getCurrentClimateWeather();
    const WeatherType old_weather = mWeather;
    const bool timer_active = mgr->mTimer != 0;

    // Targets for the rain/snow effect ratios. Only some of them are used at a time.
    float rain_ratio = 0.0f;      // mRainRatio
    float rain_intensity = 0.0f;  // mRainIntensity
    float snow_intensity = 0.0f;  // mSnowIntensity

    // Whether the weather was already handled above and the generic handling must be skipped.
    bool handled_weather = false;
    if (old_weather < WeatherType::Invalid) {
        // Temperature extremes convert rain to snow and vice versa.
        bool apply_ratios = false;
        bool has_effect = false;

        if (old_weather == WeatherType::Rain || old_weather == WeatherType::Snow ||
            old_weather == WeatherType::BlueskyRain) {
            TempMgr* temp_mgr = mgr->getTempMgr();
            const f32 temperature = temp_mgr->calcTemperature();
            if (temperature <= -2.0f || temp_mgr->getTempExtreme() <= -2.0f) {
                if (new_weather == WeatherType::Rain) {
                    new_weather = WeatherType::Snow;
                    if (mWeather == WeatherType::Rain)
                        mWeather = WeatherType::Snow;
                }
            } else if (new_weather == WeatherType::Rain && mWeather == WeatherType::Snow) {
                new_weather = WeatherType::Rain;
                mWeather = WeatherType::Rain;
            }

            if (mWeatherStrength >= 0.65f || mEffectTimer0 != 0) {
                apply_ratios = true;
                if (new_weather == WeatherType::BlueskyRain || new_weather == WeatherType::Rain) {
                    rain_intensity = 1.0f;
                    rain_ratio = 0.725f;
                    snow_intensity = 0.8f;
                    has_effect = true;
                }
            }
        } else if (old_weather == WeatherType::HeavyRain || old_weather == WeatherType::HeavySnow ||
                   old_weather == WeatherType::ThunderRain) {
            if (old_weather == WeatherType::ThunderRain &&
                (mWeatherStrength >= 0.3f || mEffectTimer1 != 0))
                mEffectTimer1 = 4;

            if (new_weather == WeatherType::HeavyRain || new_weather == WeatherType::ThunderRain) {
                TempMgr* temp_mgr = mgr->getTempMgr();
                const f32 temperature = temp_mgr->calcTemperature();
                if (temperature <= -2.0f || temp_mgr->getTempExtreme() <= -2.0f) {
                    new_weather = WeatherType::HeavySnow;
                    if (mWeather == WeatherType::HeavyRain || mWeather == WeatherType::ThunderRain)
                        mWeather = WeatherType::HeavySnow;
                } else if (mWeather == WeatherType::HeavySnow) {
                    mWeather = new_weather;
                }
            }

            if (mWeatherStrength >= 0.65f || mEffectTimer0 != 0) {
                apply_ratios = true;
                if (new_weather == WeatherType::HeavyRain ||
                    new_weather == WeatherType::ThunderRain) {
                    rain_intensity = 1.2f;
                    rain_ratio = 0.8f;
                    snow_intensity = 1.0f;
                    has_effect = true;
                }
            }
        }

        if (apply_ratios) {
            mEffectTimer0 = 4;
            if (has_effect && mEffectValue0 > 0.8f) {
                VFR::lerp(&mRainRatio, rain_ratio, 0.1f, 0.005f, 0.005f);
                VFR::lerp(&mRainIntensity, rain_intensity, 0.1f, 0.005f, 0.005f);
                if (timer_active) {
                    mRainRatio = rain_ratio;
                    mRainIntensity = rain_intensity;
                }
                handled_weather = true;
            }
        }
    }

    if (!handled_weather) {
        if (old_weather == WeatherType::Snow || old_weather == WeatherType::HeavySnow) {
            VFR::lerp(&mRainRatio, 0.0f, 0.1f, 0.025f, 0.025f);
            VFR::lerp(&mRainIntensity, 0.0f, 0.1f, 0.025f, 0.025f);
        } else if (old_weather == WeatherType::Bluesky) {
            VFR::lerp(&mRainRatio, 0.0f, 0.1f, 0.001f, 0.001f);
            VFR::lerp(&mRainIntensity, 0.0f, 0.1f, 0.001f, 0.001f);
        } else {
            VFR::lerp(&mRainRatio, 0.0f, 0.1f, 0.0005f, 5e-05f);
            VFR::lerp(&mRainIntensity, 0.0f, 0.1f, 0.0005f, 5e-05f);
        }

        if (timer_active) {
            mRainRatio = 0.0f;
            mRainIntensity = 0.0f;
        }
    }

    if (snow_intensity > 0.0f) {
        VFR::lerp(&mSnowIntensity, snow_intensity, 0.1f, 0.00125f, 0.00125f);
        if (timer_active)
            mSnowIntensity = snow_intensity;
    } else if (old_weather == WeatherType::Bluesky) {
        VFR::lerp(&mSnowIntensity, 0.0f, 0.1f, 0.001f, 0.001f);
        if (timer_active)
            mSnowIntensity = 0.0f;
    } else {
        VFR::lerp(&mSnowIntensity, 0.0f, 0.1f, 0.0005f, 5e-05f);
        if (timer_active)
            mSnowIntensity = 0.0f;
    }

    if (Graphics* graphics = Graphics::instance()) {
        f32 intensity = mRainIntensity;
        if (mRainIntensityOverrideTimer != 0) {
            intensity = static_cast<f32>(mRainIntensityOverride);
            mRainIntensity = intensity;
        }
        graphics->setRainRatio(mRainRatio, intensity);
    }

    if (mWeather == new_weather || mWeatherStrength < 0.99f) {
        f32 t;
        f32 max_delta;
        if (mgr->getTempExtreme() != Manager::TemperatureExtreme::None) {
            t = 0.1f;
            max_delta = mWeatherBlendMaxDelta;
        } else if (mgr->getWeatherType() != WeatherType::Invalid) {
            t = 0.01f;
            max_delta = 0.0025f;
        } else {
            t = 0.01f;
            max_delta = 0.002f;
        }

        VFR::lerp(&mWeatherStrength, 1.0f, t, max_delta, max_delta);
        if (timer_active)
            mWeatherStrength = 1.0f;
    } else {
        mWeather2 = mWeather;
        mWeatherStrength = 0.0f;
        mWeather = new_weather;
    }

    if (mgr->getIgnitedLevel(mgr->mCameraPos) > 0 && mgr->mIgnitedTimer == 0)
        mEffectTimer3 = 4;

    const TimeMgr* time_mgr = mgr->getTimeMgr();
    const f32 time = time_mgr->getTime();

    int time_division;
    if (time < 60.0f)
        time_division = 5;
    else if (time < 120.0f)
        time_division = 0;
    else if (time < 180.0f)
        time_division = 1;
    else if (time < 240.0f)
        time_division = 2;
    else if (time < 300.0f)
        time_division = 3;
    else if (time < 360.0f)
        time_division = 4;
    else
        time_division = 5;

    const u8 day_of_week = time_mgr->getNumberOfDays() % 7;
    if (day_of_week != mWeekDay) {
        mWeekDay = day_of_week;
        calcNewWeathers();
    }

    if (mTimeDivision != time_division)
        mTimeDivision = time_division;

    const int hour = time_mgr->getHour();
    const int minute = time_mgr->getMinute();

    if (hour != static_cast<s32>(mLastHour)) {
        if (mgr->getStageType() != StageType::OpenWorldTest) {
            rerollClimateWindDirections();
            rerollClimateWindPowers();
        }

        mBlueskyRainFlag = 0;
        if (time >= 90.0f && time < 270.0f && new_weather == WeatherType::Bluesky &&
            sead::GlobalRandom::instance()->getU32(100) < mBlueskyRainRate)
            mBlueskyRainFlag = 1;
        mLastHour = hour;
    }

    if (minute >= 31 && sead::GlobalRandom::instance()->getU32(900) == 0)
        mBlueskyRainFlag = 0;

    bool force_full = timer_active;
    if (mgr->getWeatherType() != WeatherType::Invalid)
        force_full = timer_active || !mgr->mWeatherBlending;

    bool strong = force_full;
    if (mgr->isAocField())
        strong = force_full && mgr->getTempExtreme() == Manager::TemperatureExtreme::None;

    f32 weather_delta;
    f32 effect_delta;
    f32 min_delta;
    f32 heavy_delta;
    if (strong) {
        weather_delta = 1.0f;
        effect_delta = 1.0f;
        min_delta = 1.0f;
        heavy_delta = 1.0f;
        mWeatherStrength = 1.0f;
    } else {
        weather_delta = 0.01f;
        effect_delta = 0.1f;
        min_delta = 0.001f;
        heavy_delta = 0.002f;
    }

    if (evt::Manager::instance()->isRunning()) {
        if (mEffectTimer0)
            --mEffectTimer0;
        if (mEffectTimer1)
            --mEffectTimer1;
        if (mEffectTimer3)
            --mEffectTimer3;
        if (mEffectTimer5)
            --mEffectTimer5;
        if (mEffectTimer6)
            --mEffectTimer6;
        if (mEffectTimer7)
            --mEffectTimer7;
        if (mEffectTimer8)
            --mEffectTimer8;
    }
    if (mEffectTimer4)
        --mEffectTimer4;
    if (mEffectTimer9)
        --mEffectTimer9;
    if (mEffectTimer2)
        --mEffectTimer2;

    f32 effect = 0.0f;
    if (mEffectTimer0 != 0 && mWeather < WeatherType::Invalid) {
        if (mWeather == WeatherType::Rain || mWeather == WeatherType::Snow ||
            mWeather == WeatherType::BlueskyRain) {
            effect = 1.0f;
        } else if (mWeather == WeatherType::HeavyRain || mWeather == WeatherType::HeavySnow ||
                   mWeather == WeatherType::ThunderRain) {
            heavy_delta *= 2.0f;
            effect = 2.0f;
            if (heavy_delta >= 1.0f)
                heavy_delta = 1.0f;
        } else {
            heavy_delta = sead::Mathf::min(heavy_delta * 2.0f, 1.0f);
        }
    } else {
        heavy_delta = sead::Mathf::min(heavy_delta * 2.0f, 1.0f);
    }
    VFR::lerp(&mEffectValue0, effect, effect_delta, heavy_delta, min_delta);

    effect = 0.0f;
    if (mEffectTimer1 != 0 &&
        (evt::Manager::instance()->isRunning() || mWeather == WeatherType::ThunderRain))
        effect = 1.0f;
    VFR::lerp(&mEffectValue1, effect, effect_delta, heavy_delta, min_delta);

    effect = mEffectTimer2 != 0 ? 1.0f : 0.0f;
    VFR::lerp(&mEffectValue2, effect, effect_delta, weather_delta, weather_delta);

    effect = 0.0f;
    if (mEffectTimer3 != 0 && mEffectTimer4 == 0) {
        effect = 1.0f;
        switch (mgr->getIgnitedLevel(mgr->mCameraPos)) {
        case 0:
            effect = 0.0f;
            break;
        case 1:
            effect = 0.33f;
            break;
        case 2:
            effect = 0.66f;
            break;
        case 3:
            effect = 1.0f;
            break;
        }
    }
    VFR::lerp(&mEffectValue3, effect, 0.1f, 0.01f, 0.01f);
    if (mgr->mIgnitedTimer != 0 && mEffectTimer4 == 0)
        mEffectValue3 = effect;

    effect = mEffectTimer5 != 0 ? 1.0f : 0.0f;
    VFR::lerp(&mEffectValue4, effect, effect_delta, weather_delta, weather_delta);
    effect = mEffectTimer6 != 0 ? 1.0f : 0.0f;
    VFR::lerp(&mEffectValue5, effect, effect_delta, weather_delta, weather_delta);
    effect = mEffectTimer7 != 0 ? 1.0f : 0.0f;
    VFR::lerp(&mEffectValue6, effect, effect_delta, weather_delta, weather_delta);
    effect = mEffectTimer8 != 0 ? 1.0f : 0.0f;
    VFR::lerp(&mEffectValue7, effect, effect_delta, weather_delta, weather_delta);
    effect = mEffectTimer9 != 0 ? 1.0f : 0.0f;
    mEffectValue8 = effect;

    calcLightning();
    calcForecastWeather();
}

bool WeatherMgr::isBelowFreezing() const {
    auto* mgr = Manager::instance();
    const f32 temperature = mgr->getTempMgr()->calcTemperature();
    const f32 extreme = mgr->getTempMgr()->getTempExtreme();
    return temperature <= -2.0f || extreme <= -2.0f;
}

void WeatherMgr::setWeatherEffect(s32 type) {
    switch (type) {
    case 0:
        mEffectTimer2 = 4;
        break;
    case 1:
        mEffectTimer3 = 4;
        break;
    case 2:
        mEffectTimer6 = 4;
        break;
    case 3:
        mEffectTimer7 = 4;
        break;
    case 4:
        mEffectTimer8 = 4;
        break;
    case 5:
        mEffectTimer5 = 4;
        break;
    case 6:
        mEffectTimer9 = 4;
        break;
    }
}

void WeatherMgr::updateLightningRequestTimers() {
    if (mBluffThunderOffTimer)
        --mBluffThunderOffTimer;
    if (mLightningTargetChangeTimer)
        --mLightningTargetChangeTimer;
    if (mLightningCountdownResetTimer)
        --mLightningCountdownResetTimer;
}

void WeatherMgr::updateRainIntensityOverrideTimer() {
    if (mRainIntensityOverrideTimer)
        --mRainIntensityOverrideTimer;
}

template <s32 Interval>
WeatherType WeatherMgr::getClimateWeather(Climate climate) const {
    static_assert(Interval >= 0 && Interval < 6);
    const auto weather = mWeatherTable[u32(climate) < NumClimates ? int(climate) : 0][Interval];
    if (u8(weather) >= NumWeatherTypes)
        return WeatherType::Bluesky;
    return weather;
}

template WeatherType WeatherMgr::getClimateWeather<0>(Climate) const;
template WeatherType WeatherMgr::getClimateWeather<1>(Climate) const;
template WeatherType WeatherMgr::getClimateWeather<2>(Climate) const;
template WeatherType WeatherMgr::getClimateWeather<3>(Climate) const;
template WeatherType WeatherMgr::getClimateWeather<4>(Climate) const;
template WeatherType WeatherMgr::getClimateWeather<5>(Climate) const;

namespace {

sead::Vector3f getLightningDirection(const sead::Vector3f& from, const sead::Vector3f& to) {
    const auto direction = to - from;
    const f32 distance = direction.length();
    if (distance != 0.0f)
        return direction * (1.0f / distance);
    return {1.0f, 0.0f, 0.0f};
}

}  // namespace

sead::Vector3f WeatherMgr::calcFarLightningPosition(f32 distance, f32 angle_offset) {
    const auto* camera = CameraMgr::instance()->getLookAtCamera();
    if (!camera)
        return {0.0f, 0.0f, 0.0f};

    const auto pos = camera->getPos();
    auto direction = getLightningDirection(pos, camera->getAt());
    direction.normalize();
    if (angle_offset != 0.0f) {
        const f32 azimuth = std::atan2(direction.x, direction.z) - angle_offset;
        direction.x = std::sin(azimuth);
        direction.z = std::cos(azimuth);
    }
    return pos + direction * distance;
}

// NON_MATCHING: the compiler assigns different registers to the horizontal components and
// schedules the X product's move after the vertical offset instead of before it.
void WeatherMgr::updateLightningDirection(const sead::Vector3f& target) {
    const auto* camera = CameraMgr::instance()->getLookAtCamera();
    if (!camera)
        return;

    auto projected = target;
    projected.y = camera->getPos().y;
    auto direction = getLightningDirection(projected, camera->getPos());
    direction.y -= 0.6f;
    mLightningDir = direction;
}

void WeatherMgr::emitFarLightning() {
    const f32 offset = sead::GlobalRandom::instance()->getF32Range(-0.65f, 0.65f);
    auto position = calcFarLightningPosition(2000.0f, offset);
    auto* actor = reaction::ReactionMgr::instance()->getChemicalProc();
    if (!actor)
        return;

    // The distant bolt follows the world camera's height, not the elevation of the view ray.
    position.y = Manager::instance()->mCameraPos.y;
    ::eft::Effect effect;
    xlink::xlinkSearchAndEmit(actor, "Far_Lightning", xlink::SearchType::Both, &effect);
    auto* event = static_cast<xlink2::EventELink*>(effect.mELink.getEvent());
    if (!event || event->getCreateId() != u32(effect.mELink.getCreateId()))
        return;

    auto& param = event->getDelayEmitParam();
    param.position = position;
    param.scale = {1.0f, 1.0f, 1.0f};
    param.flag1.setBit(2);
}

void WeatherMgr::notifyLightningTargetChanged() {
    // A new target can extend a nearly expired countdown to half its normal duration.
    mLightningTargetChangeTimer = 4;
}

void WeatherMgr::requestLightningCountdownReset() {
    mLightningCountdownResetTimer = 4;
}

void WeatherMgr::setLightningStrikeTimer(s32 frames) {
    if (isLightningStrikePending()) {
        mLightningTimerMax = frames;
        mLightningTimer = frames;
    }
}

s32 WeatherMgr::getLightningStrikeTimer() const {
    if (isLightningStrikePending())
        return mLightningTimer;
    return 0;
}

bool WeatherMgr::isRaining() const {
    bool raining = false;
    if (!isBelowFreezing() && Manager::instance()->getWeatherMgr()->mEffectValue0 > 0.1f)
        raining = true;
    return raining;
}

bool WeatherMgr::isSnowing() const {
    bool snowing = false;
    if (isBelowFreezing() && Manager::instance()->getWeatherMgr()->mEffectValue0 > 0.1f)
        snowing = true;
    return snowing;
}

}  // namespace ksys::world
