#include "KingSystem/Sound/sndEnvSePointMgr.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Player/actIPlayer.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Sound/sndBgm.h"
#include "KingSystem/Sound/sndDuckingMgr.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/XLink/XLink.h"

namespace ksys::snd {

// NON_MATCHING: the compiler reloads the neutral rate after getWeather and tests for thunder
// by setting the low bit and comparing with ThunderRain instead of masking it off.
void EnvSePointMgr::updateWeatherFade(bool immediate) {
    using Weather = world::WeatherType;
    Weather weather = Weather::Bluesky;
    f32 rate = 1.0f;
    if (auto* mgr = world::Manager::instance()->getWeatherMgr()) {
        weather = mgr->getWeather();
        const f32 effect = mgr->mEffectValue0;
        // Precipitation can still be fading out after the weather has cleared.
        if (weather != Weather::Bluesky && weather != Weather::Cloudy &&
            weather != Weather::ThunderStorm)
            mLastPrecipitation = weather;
        if (effect > 0.0f) {
            switch (mLastPrecipitation) {
            case Weather::HeavyRain:
            case Weather::HeavySnow:
            case Weather::ThunderRain:
                rate *= 0.5f;
                break;
            case Weather::BlueskyRain:
                rate *= 0.9f;
                break;
            default:
                rate *= 0.707f;
                break;
            }
        }
    }

    const f32 temperature = world::Manager::instance()->getTempMgr()->getTemperature();
    if (temperature <= -1.0f)
        rate *= 0.5f;
    else if (temperature >= 40.0f)
        rate *= 0.6f;
    if (weather == Weather::ThunderRain || weather == Weather::ThunderStorm)
        rate *= 0.707f;

    if (immediate)
        mWeatherFade.setValueImmediate(rate);
    else if (rate != mWeatherFade.getTargetValue())
        mWeatherFade.moveTo(rate, 10.0f);

    if (XLink::sInstance)
        XLink::setGlobalPropertyValue(XLink::sInstance, 0x26, mWeatherFade.getValue());
    mWeatherFade.calc();
}

static f32 calcHeightAboveGround(const sead::Vector3f& position) {
    auto* placement = map::PlacementMgr::instance();
    if (!placement || !placement->mTeraSystem)
        return 0.0f;

    const sead::Vector2f xz{position.x, position.z};
    f32 ground = 0.0f;
    if (!tera::queryTerrainHeight(&ground, xz, placement->mTeraSystem, 0xffffffff, 0))
        return 0.0f;
    return position.y - ground;
}

void EnvSePointMgr::updatePlayerHeightAboveGround() {
    auto position = sead::Vector3f::zero;
    f32 height = 0.0f;
    if (act::ActorSystem::instance()->getPlayerPosition(&position) &&
        act::ActorSystem::instance()->getPlayer() &&
        act::ActorSystem::instance()->getPlayerIPlayer()->isAirborneAction()) {
        height = calcHeightAboveGround(position);
    }
    mPlayerHeightAboveGround = height;
}

void EnvSePointMgr::updateBattleEnvDucking() {
    if (act::BaseProcMgr::instance()->getMode() != act::BaseProcMgr::Mode::Normal)
        return;
    auto* ducking = SoundMgr::instance()->mDuckingMgr;
    if (!ducking)
        return;

    const auto* vfr = VFR::instance();
    const f32 elapsed = vfr->getIntervalRatio() * vfr->getFrameTime();
    if (shouldDuckBattleEnv()) {
        constexpr f32 start_delay = 0.01f;
        const f32 previous = mDuckStartTimer;
        mDuckStartTimer += elapsed;
        if (previous < start_delay && mDuckStartTimer >= start_delay)
            ducking->startDucking(DuckerType::cBattleEnv);
        mDuckStartTimer = sead::Mathf::clampMax(mDuckStartTimer, start_delay);
        mDuckReleaseTimer = 0.0f;
    } else {
        constexpr f32 release_delay = 1.0f;
        const f32 previous = mDuckReleaseTimer;
        mDuckReleaseTimer += elapsed;
        if (previous < release_delay && mDuckReleaseTimer >= release_delay)
            ducking->stopDucking(DuckerType::cBattleEnv, false);
        mDuckReleaseTimer = sead::Mathf::clampMax(mDuckReleaseTimer, release_delay);
        mDuckStartTimer = 0.0f;
    }
}

WaterObjSound* EnvSePointMgr::getWaterObjSound() const {
    return mWaterObjSound;
}

}  // namespace ksys::snd
