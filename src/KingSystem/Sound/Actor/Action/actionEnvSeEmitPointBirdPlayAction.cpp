#include "KingSystem/Sound/Actor/Action/actionEnvSeEmitPointBirdPlayAction.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/Sound/sndEnvSeEmitPoint.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldTimeMgr.h"

namespace ksys::snd {

EnvSeEmitPointBirdPlayAction::EnvSeEmitPointBirdPlayAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EnvSeEmitPointBirdPlayAction::~EnvSeEmitPointBirdPlayAction() = default;

// NON_MATCHING: the compiler shares the climate store for Temperate with the other matches
// and prepares the Ard index before comparing the whole name.
bool EnvSeEmitPointBirdPlayAction::init_(sead::Heap* heap) {
    const auto& name = mActor->getName();
    if (name == "EnvSeEmitPointBirdTemperate")
        mClimate = Climate::Temperate;
    else if (name == "EnvSeEmitPointBirdSubTropic")
        mClimate = Climate::SubTropic;
    else if (name == "EnvSeEmitPointBirdTropical")
        mClimate = Climate::Tropical;
    else if (name == "EnvSeEmitPointBirdSubarctic")
        mClimate = Climate::Subarctic;
    else if (name == "EnvSeEmitPointBirdArctic")
        mClimate = Climate::Arctic;
    else if (name == "EnvSeEmitPointBirdArd")
        mClimate = Climate::Ard;
    else if (name == "EnvSeEmitPointBirdWet")
        mClimate = Climate::Wet;
    else if (name == "EnvSeEmitPointBirdWetSubtropic")
        mClimate = Climate::WetSubtropic;
    return true;
}

inline void EnvSeEmitPointBirdPlayAction::scheduleNextChirp() {
    mLastAttempt.setNow();
    const f32 rate = getPlayRate();
    s64 interval_ms = -1000;
    if (rate > 0.0f) {
        const f32 speed = sead::Mathf::clampMin(rate, 0.2f);
        const f32 seconds = sead::GlobalRandom::instance()->getF32Range(0.5f / speed, 8.0f / speed);
        interval_ms = s64(seconds * 1000.0f);
    }
    mInterval.setMilliSeconds(interval_ms);
}

void EnvSeEmitPointBirdPlayAction::enter_(ksys::act::ai::InlineParamPack* params) {
    scheduleNextChirp();
    mResumeTime.setNow();
}

// NON_MATCHING: the compiler materializes the result of DynamicCast and tests that pointer
// instead of branching directly on the RTTI check. The manager and culling guards are unchanged.
void EnvSeEmitPointBirdPlayAction::calc_() {
    auto* mgr = SoundMgr::instance()->mEnvSePointMgr;
    if (mgr && mgr->mOutdoorLifeDucked) {
        mResumeTime.setNow();
        mResumeTime += sead::TickSpan::makeFromSeconds(6);
        mInterval = 0;
    }

    if (mLastAttempt.diffToNow().toS64() <= mInterval.toS64())
        return;

    if (mInterval.toS64() > 0) {
        const auto* point = sead::DynamicCast<EnvSeEmitPoint>(mActor);
        if (point && mgr && !point->mIsCulled) {
            if (auto* chirps = mgr->mBirdChirps) {
                auto position = mActor->getMtx().getTranslation();
                position.x += sead::GlobalRandom::instance()->getF32Range(-10.0f, 10.0f);
                position.z += sead::GlobalRandom::instance()->getF32Range(-10.0f, 10.0f);
                chirps->play(mClimate, position, point->mForestDensity);
            }
        }
    }
    scheduleNextChirp();
}

void EnvSeEmitPointBirdPlayAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void EnvSeEmitPointBirdPlayAction::loadParams_() {}

f32 EnvSeEmitPointBirdPlayAction::getPlayRate() const {
    f32 time = world::Manager::instance()->getTimeMgr()->getTime();
    auto* mgr = SoundMgr::instance()->mEnvSePointMgr;
    if (mgr && mgr->mTimeOverride >= 0.0f)
        time = mgr->mTimeOverride;

    auto* point = sead::DynamicCast<EnvSeEmitPoint>(mActor);
    if (point && !point->mIsInitialized)
        return 0.0f;
    if (sead::TickTime().toTicks() < mResumeTime.toTicks())
        return 0.0f;

    auto* env = world::Manager::instance()->getEnvMgr();
    if (env && env->getPaletteSet() == 7 && env->getPaletteSetTransition() > 0.0f)
        return 0.0f;

    f32 rate;
    if (time >= 60.0f && time < 75.0f)
        rate = 0.75f;
    else if (time >= 75.0f && time < 105.0f)
        rate = 1.5f;
    else if (time >= 105.0f && time < 120.0f)
        rate = 1.0f;
    else if (time >= 120.0f && time < 270.0f)
        rate = 1.0f;
    else if (time >= 270.0f && time < 285.0f)
        rate = 1.2f;
    else
        rate = 0.5f;
    if (mgr)
        rate *= mgr->mWeatherFade.getValue();
    return rate;
}

}  // namespace ksys::snd
