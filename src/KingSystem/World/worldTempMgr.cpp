#include "KingSystem/World/worldTempMgr.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/System/VFR.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/World/worldDefines.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldTimeMgr.h"

namespace ksys::world {
// Result is equivalent to sead::lerp, but it uses another set of operations
static f32 blendValue(f32 a, f32 b, f32 t) {
    return a * t + b * (1.0f - t);
}

static float getWeatherTemperatureOffset(WeatherType weather) {
    switch (weather) {
    case WeatherType::Bluesky:
        return 0.0f;
    case WeatherType::Cloudy:
        return -1.5f;
    case WeatherType::Rain:
        return -3.0f;
    case WeatherType::HeavyRain:
        return -3.0f;
    case WeatherType::Snow:
        return -3.0f;
    case WeatherType::HeavySnow:
        return -3.0f;
    case WeatherType::ThunderStorm:
        return -1.5f;
    default:
        return -3.0f;
    }
}

static float calcExtremeOffset(float base, float maxOffset, float targetExtreme) {
    if (targetExtreme >= 0.0f) {
        if (base + maxOffset <= targetExtreme) {
            return maxOffset;
        }

        if (base < targetExtreme) {
            return targetExtreme - base;
        }
    } else {
        if (base + maxOffset >= targetExtreme) {
            return maxOffset;
        }

        if (base > targetExtreme) {
            return targetExtreme - base;
        }
    }

    return 0.0f;
}

TempMgr::TempMgr() {
    reset();
}

void TempMgr::reset() {
    mHumidity = 0.0f;
    mTemperature = 23.0f;
    mTemperatureForUI = 23.0f;
    mPlayerTemperature = 23.0f;
    mTemperature2 = 23.0f;
    mVFRTemperature.value = 23.0f;
    mVFRTemperature.prev_value = 23.0f;
    mStepValue = 0.4f;
    mTempMax = 50.0f;
    mTempMin = -50.0f;
    mCurrentHour = -1;
    mCurrentClimate = Climate(-1);
    mMoisture = 0.0f;
    mWeatherMoistureTimer = 0.0f;
    mWeatherMoisture = 0.0f;
    mMoistureTimer = 0;
    mWeatherOffset = 0.0f;
    mPlayerElevation = 0.0f;
    mTempExtreme = 0.0f;
    mSpeedupTimer = 0;
    mFogMinusCorrection = 0.2f;
    mBloomThreshold = 1.0f;
    mBloomIntensity = 1.0f;
}

TempMgr::~TempMgr() {
    // Explicitly destroy the VFRValue members: the original destructor also stores the vtable
    // pointer before destroying the base class.
    mVFRTemperature.~VFRValue();
    mVFRTemperatureForUI.~VFRValue();
}

void TempMgr::init_(sead::Heap* heap) {}

float TempMgr::calcTemperature() {
    mPlayerElevation = Manager::instance()->getPlayerPos().y;
    float day_temp = Manager::instance()->calcTempDay(mPlayerElevation);
    float night_temp = Manager::instance()->calcTempNight(mPlayerElevation);

    // Lerp between day and night temperature: 0.0 is day. 1.0 is night
    float current_day_time = Manager::instance()->getTimeMgr()->getTemperatureMultiplier();
    float temperature = sead::lerp(day_temp, night_temp, current_day_time);

    // If the temperature is set, we should just return it blindly
    // but if not, we calculate how weather affects the temperature
    if (!Manager::instance()->isTemperatureSet()) {
        WeatherType weather = Manager::instance()->getWeatherMgr()->getWeather();
        WeatherType weather2 = Manager::instance()->getWeatherMgr()->getWeather2();

        float current_weather_rate = Manager::instance()->getWeatherMgr()->mWeatherStrength;
        float start_temp = getWeatherTemperatureOffset(weather);
        float end_temp = getWeatherTemperatureOffset(weather2);

        // Blend between the weather types
        mWeatherOffset = blendValue(start_temp, end_temp, current_weather_rate);
        return temperature + mWeatherOffset;
    }

    mWeatherOffset = 0.0f;
    return temperature;
}

float TempMgr::calcRandomMoisture() {
    float random = sead::GlobalRandom::instance()->getF32();
    int hour = Manager::instance()->getTimeMgr()->getHour();

    float t = random;

    // On average higher moisture between 5-9am if the fogtype isn't 1
    if (Manager::instance()->getFogType() != FogType::WindDriven && hour >= 5 && hour <= 9) {
        t = random * 0.5f + 0.5f;
    }

    float max = Manager::instance()->getMoistureMax();
    float min = Manager::instance()->getMoistureMin();
    return sead::lerp(min, max, t);
}

// NON_MATCHING: the 0.5f value stored into `max_delta` is scheduled one step later than in the
// original. Apart from that scheduling difference the code is identical.
void TempMgr::calcType2_() {
    Manager* manager = Manager::instance();

    const int hour = manager->getTimeMgr()->getHour();
    const Climate climate = manager->getCurrentClimate();

    if (mCurrentClimate != climate) {
        mMoisture = calcRandomMoisture();
        mCurrentClimate = climate;
    }
    if (mCurrentHour != hour) {
        mMoisture = calcRandomMoisture();
        mCurrentHour = hour;
    }

    const WeatherType weather = manager->getWeatherMgr()->getWeather();

    float moisture = mMoisture;
    float bloom_threshold = 1.0f;
    float bloom_intensity = 1.0f;
    bool weather_influence_active = false;

    const float weather_blend = manager->getWeatherMgr()->mWeatherStrength;
    if (weather_blend >= 0.9f) {
        switch (weather) {
        case WeatherType::Cloudy:
        case WeatherType::ThunderStorm:
            moisture += manager->getEnvMgr()->mWeatherInfluences[0].AddMoisture.ref();
            bloom_threshold = manager->getEnvMgr()->mWeatherInfluences[0].BloomThreshhold.ref();
            bloom_intensity = manager->getEnvMgr()->mWeatherInfluences[0].BloomIntencity.ref();
            mWeatherMoistureTimer = 0.5f;
            weather_influence_active = true;
            break;
        case WeatherType::Rain:
            moisture += manager->getEnvMgr()->mWeatherInfluences[2].AddMoisture.ref();
            mWeatherMoistureTimer = 15.0f;
            mWeatherMoisture = manager->getEnvMgr()->mWeatherInfluences[2].AddMoisture.ref();
            bloom_threshold = manager->getEnvMgr()->mWeatherInfluences[2].BloomThreshhold.ref();
            bloom_intensity = manager->getEnvMgr()->mWeatherInfluences[2].BloomIntencity.ref();
            weather_influence_active = true;
            break;
        case WeatherType::HeavyRain:
        case WeatherType::ThunderRain:
            moisture += manager->getEnvMgr()->mWeatherInfluences[3].AddMoisture.ref();
            mWeatherMoistureTimer = 15.0f;
            mWeatherMoisture = manager->getEnvMgr()->mWeatherInfluences[3].AddMoisture.ref();
            bloom_threshold = manager->getEnvMgr()->mWeatherInfluences[3].BloomThreshhold.ref();
            bloom_intensity = manager->getEnvMgr()->mWeatherInfluences[3].BloomIntencity.ref();
            weather_influence_active = true;
            break;
        case WeatherType::Snow:
            moisture += manager->getEnvMgr()->mWeatherInfluences[2].AddMoisture.ref();
            mWeatherMoistureTimer = 0.5f;
            mWeatherMoisture = manager->getEnvMgr()->mWeatherInfluences[2].AddMoisture.ref();
            bloom_threshold = manager->getEnvMgr()->mWeatherInfluences[2].BloomThreshhold.ref();
            bloom_intensity = manager->getEnvMgr()->mWeatherInfluences[2].BloomIntencity.ref();
            weather_influence_active = true;
            break;
        case WeatherType::HeavySnow:
            moisture += manager->getEnvMgr()->mWeatherInfluences[3].AddMoisture.ref();
            mWeatherMoistureTimer = 0.5f;
            mWeatherMoisture = manager->getEnvMgr()->mWeatherInfluences[3].AddMoisture.ref();
            bloom_threshold = manager->getEnvMgr()->mWeatherInfluences[3].BloomThreshhold.ref();
            bloom_intensity = manager->getEnvMgr()->mWeatherInfluences[3].BloomIntencity.ref();
            weather_influence_active = true;
            break;
        case WeatherType::BlueskyRain:
            moisture += manager->getEnvMgr()->mWeatherInfluences[1].AddMoisture.ref();
            mWeatherMoistureTimer = 15.0f;
            mWeatherMoisture = manager->getEnvMgr()->mWeatherInfluences[1].AddMoisture.ref();
            bloom_threshold = manager->getEnvMgr()->mWeatherInfluences[1].BloomThreshhold.ref();
            bloom_intensity = manager->getEnvMgr()->mWeatherInfluences[1].BloomIntencity.ref();
            weather_influence_active = true;
            break;
        default:
            break;
        }
    }

    if (weather_influence_active) {
        moisture = sead::Mathf::min(100.0f, moisture);
    } else {
        moisture = sead::Mathf::min(100.0f, moisture);
        if (mWeatherMoistureTimer > 0.0f)
            moisture += mWeatherMoisture;

        if (manager->getTimeMgr()->isTimeFlowingNormally()) {
            const float delta =
                manager->getTimeMgr()->getTimeStep() * VFR::instance()->getDeltaFrame();
            mWeatherMoistureTimer = sead::Mathf::clampMin(mWeatherMoistureTimer - delta, 0.0f);
        }
    }

    bool decremented_timer = false;
    if (mMoistureTimer != 0) {
        mMoistureTimer--;
        decremented_timer = true;
    }

    float moisture_target = moisture;
    if (manager->getFogType() != FogType::Normal) {
        moisture_target = sead::Mathf::min(1.0f, manager->getWindSpeed() / 10.0f) * 60.0f;
        if (mWeatherMoistureTimer > 0.0f)
            moisture_target += mWeatherMoisture;
    }

    float max_delta = 0.1f;
    if (manager->getTimeMgr()->isFindDungeonActivated()) {
        if (decremented_timer && moisture_target > 20.0f) {
            max_delta = 0.5f;
            moisture_target = 20.0f;
        }
    } else {
        moisture_target = 7.5f;
    }

    VFR::lerp(&mHumidity, moisture_target, 0.1f, max_delta, 0.01f);

    const bool moisture_influence_finished = mWeatherMoistureTimer <= 0.0f;
    const bool lerp_bloom = weather_influence_active || moisture_influence_finished;
    if (lerp_bloom) {
        VFR::lerp(&mBloomThreshold, bloom_threshold, 0.01f, 0.01f, 0.005f);
        VFR::lerp(&mBloomIntensity, bloom_intensity, 0.01f, 0.01f, 0.005f);
    }
}

void TempMgr::calcType1_() {
    float temp = calcTemperature();

    auto& vfr = mVFRTemperature;
    const float step = getStepValue();

    mVFRTemperature.chase(temp, step);
    mVFRTemperature.updateStats();
    mTemperature2 = mVFRTemperature.value;

    mTempExtreme = 0.0f;

    float offset = 0.0f;

    switch (Manager::instance()->getTempExtreme()) {
    case Manager::TemperatureExtreme::Hot:
        mTempExtreme = 49.9f;
        offset = calcExtremeOffset(mVFRTemperature.value, mTempMax, 49.9f);
        break;
    case Manager::TemperatureExtreme::Cold:
        mTempExtreme = -9.9f;
        offset = calcExtremeOffset(mVFRTemperature.value, mTempMin, -9.9f);
        break;
    default:
        break;
    }

    mTemperatureForUI = mPlayerTemperature;
    mTemperature2 = offset + vfr.value;
    mTemperature = offset + vfr.value;
}

float TempMgr::getStepValue() const {
    float step = mStepValue;

    // If the player teleported, the temperature was set etc., we want to take BIG steps towards the
    // target
    if (mSpeedupTimer != 0 || Manager::instance()->getTempTimer() != 0) {
        step = 100.0f;
    }

    return step;
}

void TempMgr::calc_() {
    if (Manager::instance()->worldInfoIsLoaded()) {
        TempMgr::calcType1_();  // Must be called as TempMgr:: to skip vtable lookup
        TempMgr::calcType2_();
    }

    // If the player teleported, we want the temperature to change rapidly
    if (Manager::instance()->hasCameraOrPlayerMoved(20.0f))
        mSpeedupTimer = 10;

    if (mSpeedupTimer != 0)
        mSpeedupTimer--;
}

void TempMgr::setInstantTemperature() {
    mSpeedupTimer = 8;
}

void TempMgr::x() {
    mMoistureTimer = 2;
    mFogMinusCorrection = 0.2f;
}

void TempMgr::m8_null() {
    // Probably a debug function. Totally empty in exefs binary.
}
}  // namespace ksys::world
