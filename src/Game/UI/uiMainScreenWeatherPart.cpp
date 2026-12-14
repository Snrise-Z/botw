#include "Game/UI/uiMainScreenWeatherPart.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::ui {

/// The forecast icon frames, indexed by weather type. The array and the table below are writable
/// globals, yet the compiler still constant-folds their contents, whereas the original reloads
/// them from memory; that is why the forecast-icon scans below are NON_MATCHING.
WeatherForecastValue sWeatherForecastValues[] = {
    {0, 0.0f}, {1, 1.0f}, {2, 2.0f}, {8, 2.0f}, {3, 2.0f},
    {6, 3.0f}, {7, 3.0f}, {4, 4.0f}, {5, 4.0f},
};

namespace {

constexpr f32 cEpsilon = 1.1920929e-07f;

WeatherForecastTable sWeatherForecastTable = {
    0,
    0x008004ef,
    sizeof(sWeatherForecastValues) / sizeof(sWeatherForecastValues[0]),
    0,
    sWeatherForecastValues,
};

/// Returns true if `value` is close enough to `target` to be considered equal.
bool isNear(f32 value, f32 target) {
    const f32 diff = value - target;
    return diff <= cEpsilon && diff >= -cEpsilon;
}

}  // namespace

ksys::frm::State<MainScreenWeatherPart> sStateWait("::StateID_Wait",
                                                   &MainScreenWeatherPart::stateWaitEnter,
                                                   &MainScreenWeatherPart::stateWaitExec,
                                                   &MainScreenWeatherPart::stateWaitExit,
                                                   &MainScreenWeatherPart::stateWaitReceiveMessage);

ksys::frm::State<MainScreenWeatherPart>
    sStateReload("::StateID_Reload", &MainScreenWeatherPart::stateReloadEnter,
                 &MainScreenWeatherPart::stateReloadExec, &MainScreenWeatherPart::stateReloadExit,
                 &MainScreenWeatherPart::stateReloadReceiveMessage);

// NON_MATCHING: codegen only: the stores that zero the animator pointers are scheduled in a
// different order.
MainScreenWeatherPart::MainScreenWeatherPart(eui::LayoutEx* owner) : PartBase(owner) {
    for (s32 i = 0; i < 5; ++i)
        mForecastAnimators[i] = nullptr;
}

MainScreenWeatherPart::~MainScreenWeatherPart() = default;

void MainScreenWeatherPart::init() {
    mScrollAnimator = mLayout->tryCreateAnimatorAuto("Scroll", false);
    if (mScrollAnimator)
        mScrollAnimator->StopAtMin();

    mReloadAnimator = mLayout->tryCreateAnimatorAuto("Reload", false);
    if (mReloadAnimator)
        mReloadAnimator->StopAtMin();

    mNextAnimator = mLayout->tryCreateAnimatorAuto("Next", false);
    if (mNextAnimator)
        mNextAnimator->StopAtMax();

    mOffAnimator = mLayout->tryCreateAnimatorAuto("Off", false);
    if (mOffAnimator)
        mOffAnimator->StopAtMax();

    mCurrentWeatherAnimator = mLayout->tryCreateAnimatorAuto("TexPattern1", false);

    for (s32 i = 0; i < 5; ++i) {
        sead::FormatFixedSafeString<16> name("TexPattern%d", i + 2);
        mForecastAnimators[i] = mLayout->tryCreateAnimatorAuto(name.cstr(), false);
    }
}

void MainScreenWeatherPart::update() {
    mMessageTransceiver.run();
}

void MainScreenWeatherPart::onOpenStart() {
    if (!isForecastIconsUpToDate())
        applyWeatherStateAndAnims();
}

void MainScreenWeatherPart::onScreenOpenStart() {
    applyWeatherStateAndAnims();
}

void MainScreenWeatherPart::onScreenCloseStart() {}

// NON_MATCHING: codegen only: the scroll animator pointer is kept in a register across the
// WeatherMgr::getTime() call.
void MainScreenWeatherPart::applyWeatherStateAndAnims() {
    if (mScrollAnimator) {
        const f32 time = ksys::world::Manager::instance()->getWeatherMgr()->getTime();
        mScrollAnimator->Stop(time * static_cast<f32>(mScrollAnimator->GetFrameSize()));
    }

    applyForecastIcons(false);

    if (mReloadAnimator)
        mReloadAnimator->StopAtMin();

    if (mNextAnimator)
        mNextAnimator->StopAtMax();

    if (mOffAnimator)
        mOffAnimator->StopAtMax();

    auto* weather_mgr = ksys::world::Manager::instance()->getWeatherMgr();
    const s32 climate = static_cast<s32>(ksys::world::Manager::instance()->getCurrentClimate());
    const u8 weather_type = static_cast<u8>(weather_mgr->getWeatherState());
    weather_mgr->isBelowFreezing();

    mClimate = climate;
    mPrevClimate = climate;
    mWeatherType = weather_type;
    mPrevWeatherType = weather_type;

    mMessageTransceiver.changeState(&sStateWait);
}

// NON_MATCHING: codegen only: the forecast table scan and register allocation differ.
[[gnu::noinline]] bool MainScreenWeatherPart::isForecastIconsUpToDate() {
    auto* weather_mgr = ksys::world::Manager::instance()->getWeatherMgr();

    for (s32 i = 0; i < 5; ++i) {
        auto* animator = mForecastAnimators[i];
        if (!animator)
            return true;

        const u8 weather = static_cast<u8>(weather_mgr->getForecastWeather(i));

        if (sWeatherForecastTable.mCount < 1)
            return false;

        f32 value = 0.0f;
        bool found = false;
        // Keep the scan as a plain loop; the original does not unroll it.
#pragma clang loop unroll(disable)
        for (s32 j = 0; j < sWeatherForecastTable.mCount; ++j) {
            if (sWeatherForecastTable.mValues[j].weather_type == weather) {
                value = sWeatherForecastTable.mValues[j].frame;
                found = true;
                break;
            }
        }
        if (!found)
            return false;

        f32 frame;
        if (isNear(value, 2.0f) && weather_mgr->isBelowFreezing())
            frame = 4.0f;
        else if (value >= 0.0f)
            frame = value;
        else
            return false;

        if (animator->mFrame != frame)
            return false;
    }

    return true;
}

// NON_MATCHING: codegen only: the forecast table scan and register allocation differ.
[[gnu::noinline]] void MainScreenWeatherPart::applyForecastIcons(bool immediate) {
    if (immediate) {
        if (mForecastAnimators[0] && mCurrentWeatherAnimator)
            mCurrentWeatherAnimator->Stop(mForecastAnimators[0]->mFrame);

        if (mOffAnimator)
            mOffAnimator->StopAtMin();
    } else {
        if (mOffAnimator)
            mOffAnimator->PlayFromCurrent(eui::Animator::Once, 1.0f);
    }

    auto* weather_mgr = ksys::world::Manager::instance()->getWeatherMgr();

    for (s32 i = 0; i < 5; ++i) {
        const u8 weather = static_cast<u8>(weather_mgr->getForecastWeather(i));

        f32 value = 0.0f;
        bool found = false;
        if (sWeatherForecastTable.mCount > 0) {
            for (s32 j = 0; j < sWeatherForecastTable.mCount; ++j) {
                if (sWeatherForecastTable.mValues[j].weather_type == weather) {
                    value = sWeatherForecastTable.mValues[j].frame;
                    found = true;
                    break;
                }
            }
        }

        f32 frame;
        bool use_default = false;
        if (!found) {
            use_default = true;
        } else if (isNear(value, 2.0f) && weather_mgr->isBelowFreezing()) {
            frame = 4.0f;
        } else if (value >= 0.0f) {
            frame = value;
        } else {
            use_default = true;
        }

        if (use_default) {
            // The original calls this for the lookup but discards the returned text.
            if (weather < 8)
                getWeatherTypeEnumText(weather);
            frame = sWeatherForecastTable.mValues[0].frame;
        }

        if (mForecastAnimators[i])
            mForecastAnimators[i]->Stop(frame);
    }
}

// NON_MATCHING: codegen only: the forecast animator checks and register allocation differ.
bool MainScreenWeatherPart::updateWeatherChanged() {
    auto* weather_mgr = ksys::world::Manager::instance()->getWeatherMgr();
    const s32 climate = static_cast<s32>(ksys::world::Manager::instance()->getCurrentClimate());
    const u8 weather_type = static_cast<u8>(weather_mgr->getWeatherState());
    const bool raining = weather_mgr->isBelowFreezing();

    bool changed = false;
    if (climate != mClimate)
        changed = true;
    if (weather_type != mWeatherType)
        changed = true;

    mPrevClimate = mClimate;
    mPrevWeatherType = mWeatherType;
    mWasRaining = mIsRaining;
    mClimate = climate;
    mWeatherType = weather_type;
    mIsRaining = raining;

    if (raining == mWasRaining)
        return changed;

    for (s32 i = 0; i < 5; ++i) {
        auto* animator = mForecastAnimators[i];
        if (!animator)
            continue;

        const f32 frame = animator->mFrame;
        if (isNear(frame, 2.0f))
            return true;

        const bool near4 = isNear(frame, 4.0f);
        changed |= near4;
        if (near4)
            return changed;
    }

    return changed;
}

void MainScreenWeatherPart::stateWaitEnter() {}

void MainScreenWeatherPart::stateWaitExec() {
    if (updateWeatherChanged()) {
        mMessageTransceiver.changeState(&sStateReload);
        return;
    }

    if (!mScrollAnimator)
        return;

    const f32 frame = mScrollAnimator->mFrame;
    const f32 time = ksys::world::Manager::instance()->getWeatherMgr()->getTime();
    const f32 target = time * static_cast<f32>(mScrollAnimator->GetFrameSize());
    mScrollAnimator->Stop(target);

    if (target < frame) {
        applyForecastIcons(true);
        if (mNextAnimator)
            mNextAnimator->Play(eui::Animator::Once, 1.0f);
    }
}

void MainScreenWeatherPart::stateWaitExit() {}

bool MainScreenWeatherPart::stateWaitReceiveMessage(const ksys::Message& message) {
    return false;
}

void MainScreenWeatherPart::stateReloadEnter() {
    if (mReloadAnimator)
        mReloadAnimator->Play(eui::Animator::Once, 1.0f);
}

void MainScreenWeatherPart::stateReloadExec() {
    if (!mReloadAnimator)
        return;

    if (mReloadAnimator->mRate != 0.0f)
        return;

    applyForecastIcons(false);
    mMessageTransceiver.changeState(&sStateWait);
}

void MainScreenWeatherPart::stateReloadExit() {
    mReloadAnimator->Play(eui::Animator::Once, -1.0f);
}

bool MainScreenWeatherPart::stateReloadReceiveMessage(const ksys::Message& message) {
    return false;
}

}  // namespace uking::ui
