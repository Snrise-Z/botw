#include "Game/Actor/Action/actionChangeEnvForEnduranceDungeon.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldTimeMgr.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::action {

ChangeEnvForEnduranceDungeon::ChangeEnvForEnduranceDungeon(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ChangeEnvForEnduranceDungeon::~ChangeEnvForEnduranceDungeon() = default;

bool ChangeEnvForEnduranceDungeon::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ChangeEnvForEnduranceDungeon::enter_(ksys::act::ai::InlineParamPack* params) {
    mForceWeatherReset = true;
    mActor->requestUpdate();
}

void ChangeEnvForEnduranceDungeon::leave_() {
    ksys::act::ai::Action::leave_();
}

void ChangeEnvForEnduranceDungeon::loadParams_() {
    getMapUnitParam(&mWeather_m, "Weather");
    getMapUnitParam(&mIgnitedLevel_m, "IgnitedLevel");
    getMapUnitParam(&mWeatherEff_m, "WeatherEff");
    getMapUnitParam(&mPaletteSel_m, "PaletteSel");
    getMapUnitParam(&mTimeForSkyEnv_m, "TimeForSkyEnv");
    getMapUnitParam(&mTemperatureDirectDay_m, "TemperatureDirectDay");
    getMapUnitParam(&mTemperatureDirectNight_m, "TemperatureDirectNight");
}

// NON_MATCHING: the compiler keeps the null initialisations of the two local map unit parameter
// pointers together at the top of the function instead of next to their first use, folds one of
// them into the adjacent pair store, and chooses the opposite branch sense for the palette
// transition check. The logic is identical.
void ChangeEnvForEnduranceDungeon::calc_() {
    const int* weather_eff = nullptr;
    const int* palette_sel = nullptr;

    if (!mActor->checkBasicSig()) {
        mForceWeatherReset = true;
        return;
    }

    mActor->requestUpdate();

    if (*mWeather_m != -1) {
        if (mForceWeatherReset)
            ksys::world::Manager::instance()->setWeatherType(*mWeather_m, false, false, false);
        else
            ksys::world::Manager::instance()->setWeatherType(*mWeather_m, true, false, false);
        mForceWeatherReset = false;
    }

    if (*mTimeForSkyEnv_m != -1) {
        ksys::world::Manager::instance()->getTimeMgr()->setAocFieldTimeForSkyEnv(
            static_cast<f32>(*mTimeForSkyEnv_m) * 15.0f);
    }

    if (getMapUnitParam(&weather_eff, "WeatherEff") && *weather_eff != -1) {
        // Type 6 is ThunderStorm; its effect is only applied once the palette transition is done.
        if (*weather_eff != 6 ||
            ksys::world::Manager::instance()->getEnvMgr()->isPaletteSetTransitionDone()) {
            ksys::world::Manager::instance()->getWeatherMgr()->setWeatherEffect(*weather_eff);
        }
    }

    if (getMapUnitParam(&palette_sel, "PaletteSel") && *palette_sel != -1) {
        // The result of getPaletteSet is unused in the original.
        ksys::world::Manager::instance()->getEnvMgr()->getPaletteSet();
        ksys::world::Manager::instance()->getEnvMgr()->setPaletteSet(*palette_sel);
    }

    ksys::world::Manager::instance()->getEnvMgr()->setPaletteSelSpeed(2);

    if (*mTemperatureDirectDay_m < 99999.0f)
        ksys::world::Manager::instance()->setTemperatureDay(*mTemperatureDirectDay_m);

    if (*mTemperatureDirectNight_m < 99999.0f)
        ksys::world::Manager::instance()->setTemperatureNight(*mTemperatureDirectNight_m);

    if (*mIgnitedLevel_m != 0) {
        u32 hash = 0;
        if (mActor->getMapObjIter().tryGetParamUIntByKey(&hash, "HashId") && hash == 0x457b9f31) {
            ksys::world::Manager::instance()->setIgnitedLevel(
                *mIgnitedLevel_m, 125.0f, sead::Vector3f(-3350.0f, 300.0f, -2450.0f));
        } else {
            ksys::world::Manager::instance()->setIgnitedLevel(*mIgnitedLevel_m, -1.0f,
                                                              sead::Vector3f(0.0f, 0.0f, 0.0f));
        }
    }
}

}  // namespace uking::action
