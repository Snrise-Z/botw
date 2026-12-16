#include "Game/Actor/AI/aiChangeWeatherTagRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Sound/sndEventBgmRemainsElecBattle.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldSkyMgr.h"
#include "KingSystem/World/worldTempMgr.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::ai {

ChangeWeatherTagRoot::ChangeWeatherTagRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool ChangeWeatherTagRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ChangeWeatherTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addFloat(*mTemperatureDay_m, "AddTemperatureDay", -1);
    pack.addFloat(*mTemperatureNight_m, "AddTemperatureNight", -1);

    mIsElecBattleBgmOn = false;
    changeChild("通知", &pack);
    mActor->requestUpdate();
}

// NON_MATCHING: clang lays out the palette-transition test and the day/night temperature bounds
// checks with the opposite branch polarity and allocates registers differently; the executed
// logic is identical.
void ChangeWeatherTagRoot::calc_() {
    if (ksys::world::Manager::instance()->getTempTimer() != 0 ||
        ksys::evt::Manager::instance()->hasActiveEvent())
        mActor->requestUpdate();

    if (ksys::evt::Manager::instance() && ksys::evt::Manager::instance()->getActiveEvent() &&
        ksys::evt::Manager::instance()->getActiveEvent()->hasFlag(ksys::evt::Event::Flag::HasMovie))
        return;

    if (!mActor->checkBasicSig()) {
        if (!mIsElecBattleBgmOn)
            return;

        auto* bgm = ksys::snd::getRemainsElecBattleBgmMaybe();
        if (!bgm)
            return;

        bgm->mIsElecBattle = false;
        mIsElecBattleBgmOn = false;
        return;
    }

    const int* weather = nullptr;
    const int* weather_eff = nullptr;
    const int* palette_sel = nullptr;

    mActor->requestUpdate();

    if (getMapUnitParam(&weather, "Weather") && *weather != -1 && *weather <= 8)
        ksys::world::Manager::instance()->setWeatherType(*weather, true, true, false);

    if (getMapUnitParam(&weather_eff, "WeatherEff") && *weather_eff != -1) {
        if (*weather_eff != 6 ||
            ksys::world::Manager::instance()->getEnvMgr()->isPaletteSetTransitionDone())
            ksys::world::Manager::instance()->getWeatherMgr()->setWeatherEffect(*weather_eff);
    }

    if (getMapUnitParam(&palette_sel, "PaletteSel") && *palette_sel != -1) {
        const int prev_palette = ksys::world::Manager::instance()->getEnvMgr()->getPaletteSet();
        ksys::world::Manager::instance()->getEnvMgr()->setPaletteSet(*palette_sel);

        if (prev_palette != 8 && *palette_sel == 8 && !mIsElecBattleBgmOn) {
            auto* bgm = ksys::snd::getRemainsElecBattleBgmMaybe();
            if (bgm) {
                bgm->mIsElecBattle = true;
                mIsElecBattleBgmOn = true;
            }
        }
    }

    if (mPSelSpeed_m != nullptr && *mPSelSpeed_m > 0)
        ksys::world::Manager::instance()->getEnvMgr()->setPaletteSelSpeed(*mPSelSpeed_m);

    if (*mTemperatureDay_m < 99999.0f || *mTemperatureNight_m < 99999.0f) {
        ksys::world::Manager::instance()->mTempDirectDayExtra = *mTemperatureDay_m;
        ksys::world::Manager::instance()->mTempDirectNightExtra = *mTemperatureNight_m;
        ksys::world::Manager::instance()->mTempDirectTimer = 4;
    }

    if (*mTemperatureDirectDay_m < 99999.0f)
        ksys::world::Manager::instance()->setTemperatureDay(*mTemperatureDirectDay_m);
    if (*mTemperatureDirectNight_m < 99999.0f)
        ksys::world::Manager::instance()->setTemperatureNight(*mTemperatureDirectNight_m);

    if (*mCloudShadowOff_m)
        ksys::world::Manager::instance()->getSkyMgr()->mCloudShadowOffTimer = 10;

    if (*mBluffThunderOff_m)
        ksys::world::Manager::instance()->getWeatherMgr()->mBluffThunderOffTimer = 10;

    if (*mIgnitedLevel_m != 0)
        ksys::world::Manager::instance()->setIgnitedLevel(*mIgnitedLevel_m, -1.0f, {0, 0, 0});

    if (*mFogMinusCorrection_m)
        ksys::world::Manager::instance()->getTempMgr()->x();
}

void ChangeWeatherTagRoot::leave_() {
    if (!mIsElecBattleBgmOn)
        return;

    auto* bgm = ksys::snd::getRemainsElecBattleBgmMaybe();
    if (!bgm)
        return;

    bgm->mIsElecBattle = false;
    mIsElecBattleBgmOn = false;
}

void ChangeWeatherTagRoot::loadParams_() {
    getMapUnitParam(&mWeather_m, "Weather");
    getMapUnitParam(&mWeatherEff_m, "WeatherEff");
    getMapUnitParam(&mPaletteSel_m, "PaletteSel");
    getMapUnitParam(&mPSelSpeed_m, "PSelSpeed");
    getMapUnitParam(&mIgnitedLevel_m, "IgnitedLevel");
    getMapUnitParam(&mTemperatureDay_m, "TemperatureDay");
    getMapUnitParam(&mTemperatureNight_m, "TemperatureNight");
    getMapUnitParam(&mTemperatureDirectDay_m, "TemperatureDirectDay");
    getMapUnitParam(&mTemperatureDirectNight_m, "TemperatureDirectNight");
    getMapUnitParam(&mCloudShadowOff_m, "CloudShadowOff");
    getMapUnitParam(&mBluffThunderOff_m, "BluffThunderOff");
    getMapUnitParam(&mFogMinusCorrection_m, "FogMinusCorrection");
}

}  // namespace uking::ai
