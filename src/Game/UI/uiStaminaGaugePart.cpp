#include "Game/UI/uiStaminaGaugePart.h"

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/RuneMgr.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiPendingExtraEnergy.h"
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiTraceGaugeControl.h"
#include "KingSystem/System/VFR.h"
#include "nn/ui2d/ui2d_DynamicCast.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

/// Whether the stamina gauge is displayed. It is turned off while an event is playing.
KSYS_VISIBILITY_HIDDEN bool sStaminaGaugeDisplayFlag = false;
/// Whether the extra stamina gauge is displayed. It is turned off while an event is playing.
KSYS_VISIBILITY_HIDDEN bool sStaminaGaugeDisplayExFlag = false;
/// Extra stamina that the next gauge update adds to the extra stamina gauge.
KSYS_VISIBILITY_HIDDEN PendingExtraEnergy sPendingExtraEnergy;

StaminaGaugePart::StaminaGaugePart() = default;

StaminaGaugePart::~StaminaGaugePart() {
    mRingPanes.freeBuffer();
}

// NON_MATCHING: the compiler keeps the address of the gauge member in an extra register and
// reloads the gauge through it, and it schedules one argument move of the gauge range query
// differently; every branch, call and value is identical.
void StaminaGaugePart::init(sead::Heap* heap, eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;

    if (ScreenEx* screen = sead::DynamicCast<ScreenEx>(mLayout->mScreen)) {
        if (eui::ControlBase* control = screen->findControlByLayout(mLayout)) {
            mGauge = nn::ui2d::DynamicCast<eui::TraceGaugeControl*, eui::ControlBase>(control);
            if (mGauge) {
                setTargetValue(0.0f);
                setTraceValue(0.0f);
            }
        }
    }

    mSizeAnim = mLayout->tryCreateAnimatorAuto("Size", false);
    mColorAnim = mLayout->tryCreateAnimatorAuto("StaminaColor", false);
    mDamageAnim = mLayout->tryCreateAnimatorAuto("Damage", false);
    mFullAnim = mLayout->tryCreateAnimatorAuto("Full", false);
    mSpeedOnAnim = mLayout->tryCreateAnimatorAuto("SpeedOn", false);
    mStateAnim = mLayout->tryCreateAnimatorAuto("State", false);
    mSpeedAnim = mLayout->tryCreateAnimatorAuto("Speed", false);
    mShortageAnim = mLayout->tryCreateAnimatorAuto("Shortage", false);
    mRecoverLoopAnim = mLayout->tryCreateAnimatorAuto("RecoverLoop", false);

    const s32 count = getCapturePaneCount();
    mRingPanes.allocBuffer(count, heap);
    for (s32 i = 0; i < count; ++i) {
        sead::FormatFixedSafeString<32> name("N_Capture_%02d", i);
        if (eui::CapturePane* pane = findPaneByNameAndCast(mLayout, name))
            mRingPanes.pushBack(pane);
    }

    initDurationTimerSeconds(&mTimer, 0.001f);
    mState = &StaminaGaugePart::stateTrackValue;
}

void StaminaGaugePart::setTargetValue(f32 value) {
    if (!mGauge)
        return;

    f32 percent = 0.0f;
    calcGaugePercent(value, getGaugeRange(), &percent);
    mGauge->setGaugeValue(percent);
}

void StaminaGaugePart::setTraceValue(f32 value) {
    if (!mGauge)
        return;

    f32 percent = 0.0f;
    calcGaugePercent(value, getGaugeRange(), &percent);
    mGauge->setTracingValue(percent);
}

// NON_MATCHING: the damage flag is stored in each branch instead of through one shared store, and
// the check that guards the size animation update jumps to the gauge-present path instead of to the
// exit path; every branch, call and value is identical.
void StaminaGaugePart::stateTrackValue() {
    updateDurationTimer(&mTimer);
    mPrevValue = mValue;

    if (isMainScreenGaugeHidden()) {
        mShowingDamage = false;
    } else {
        const f32 value = getValue();
        mValue = value;

        if (shouldPlayDamageOnDecrease(mPrevValue, value)) {
            if (!mShowingDamage)
                mDamageValue = mPrevValue;
            mShowingDamage = true;
        } else {
            act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();
            if (!player || (!player->isDoingChargeAttack() && !(player->mPlayerFlags0 & 0x2000)))
                mShowingDamage = false;
        }

        if (mGauge && sead::Mathf::equalsEpsilon(mGauge->mTracingValue, mGauge->mGaugeValue) &&
            !mShowingDamage) {
            setMaxValueAndSizeAnim(getMaxValue());
        }
    }

    updateLayoutVisibility();
    onUpdateHook();

    if (!mLayout || mLayout->mAnimState == 0)
        return;

    setTargetValue(mValue);
    updatePlayerStateAnims();
    setTracing(true);

    if (mSpeedOnAnim)
        mSpeedOnAnim->StopAtMin();
    if (mSpeedAnim)
        mSpeedAnim->StopAtMin();

    if (mShowingDamage) {
        setTraceValue(mDamageValue);
        setTracing(false);
        initDurationTimerSeconds(&mTimer, 1.5f);
        if (mDamageAnim)
            mDamageAnim->PlayAuto(1.0f);
    } else {
        const f32 decrease = mPrevValue - mValue;
        if (decrease > 0.0f) {
            updateSpeedAnims(mValue, decrease);

            if (isDurationTimerFinished(&mTimer)) {
                initDurationTimerSeconds(&mTimer, 1.5f);
                if (mDamageAnim)
                    mDamageAnim->PlayAuto(1.0f);
            }
            setTraceValue(mValue);
        } else if (decrease < 0.0f) {
            setTraceValue(mValue);
        }
    }
}

void StaminaGaugePart::closeAndResetLayout() {
    if (mLayout && (mLayout->mAnimState == 1 || mLayout->mAnimState == 2))
        mLayout->startAnimCloseImpl_(false, false);
    if (mLayout && mLayout->mAnimState != 0)
        mLayout->startAnimCloseImpl_(false, true);

    hidePaneAndQueueMaybe(mLayout->GetPane());
}

void StaminaGaugePart::startCloseAnim(bool force) {
    if (mLayout && (mLayout->mAnimState == 1 || mLayout->mAnimState == 2))
        mLayout->startAnimCloseImpl_(false, false);

    if (force && mLayout && mLayout->mAnimState != 0)
        mLayout->startAnimCloseImpl_(false, true);
}

void StaminaGaugePart::setMaxValueAndSizeAnim(f32 max_value) {
    if (mPrevMaxValue != mMaxValue)
        mPrevMaxValue = mMaxValue;
    mMaxValue = max_value;

    const f32 rate = calcSizeAnimRate(max_value);
    const f32 frame_size = static_cast<f32>(mSizeAnim->GetFrameSize());
    mSizeAnim->Stop(rate * frame_size);
}

void StaminaGaugePart::snapTargetToTraceValue() {
    if (!mGauge)
        return;

    mGauge->setGaugeValue(mGauge->mTracingValue);
}

void StaminaGaugePart::setTracing(bool tracing) {
    if (!mGauge)
        return;

    mGauge->setTracingEnabled(tracing);
}

bool StaminaGaugePart::isTracing() const {
    if (!mGauge)
        return false;

    return mGauge->isTracingEnabled();
}

void StaminaGaugePart::update() {
    if (!isEventPlaying()) {
        sStaminaGaugeDisplayFlag = false;
        sStaminaGaugeDisplayExFlag = false;
        sPendingExtraEnergy.mPending = false;
    }

    if (mLayout && mLayout->mAnimState != 0) {
        for (eui::CapturePane& pane : mRingPanes)
            pane.mCaptureRequested = 1;
    }

    (this->*mState)();

    mSuppressShow = false;
    mSkipValueCheck = false;
}

void StaminaGaugePart::finishTracingWhenReached() {
    if (!mGauge)
        return;

    if (!mGauge->isTracingEnabled()) {
        mDamageValue = mGauge->mGaugeValue;
        return;
    }

    if (mGauge->mTracingValue >= mDamageValue) {
        mGauge->setTracingValue(mDamageValue);
    } else if (!sead::Mathf::equalsEpsilon(mGauge->mTracingValue, mGauge->mGaugeValue)) {
        return;
    }

    setTracing(false);
}

void StaminaGaugePart::returnToTrackState() {
    if (mDemoDelegate && !mDemoDelegate->invoke())
        return;

    mState = &StaminaGaugePart::stateTrackValue;
    mDemoDelegate = nullptr;
    resyncToCurrentValue();
    mShowingDamage = false;
}

void StaminaGaugePart::resyncToCurrentValue() {
    setMaxValueAndSizeAnim(getMaxValue());

    mValue = getValue();
    mPrevValue = mValue;

    setTargetValue(mValue);
    setTraceValue(mValue);

    updatePlayerStateAnims();
    if (mSpeedOnAnim)
        mSpeedOnAnim->StopAtMin();
    if (mSpeedAnim)
        mSpeedAnim->StopAtMin();
}

bool StaminaGaugePart::shouldPlayDamageOnDecrease(f32 prev, f32 cur) const {
    const f32 decrease = prev - cur;
    if (decrease <= 0.0f)
        return false;

    act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();
    if (player && player->isDashing())
        return false;

    player = act::PlayerInfo::instance()->getPlayer();
    if (player) {
        if (player->isDoingChargeAttack())
            return true;
        // Set while the player's stamina is being used up by an action.
        if (player->mPlayerFlags0 & 0x2000)
            return true;
    }

    player = act::PlayerInfo::instance()->getPlayer();
    if (player && (player->mPlayerFlags4 & 0x8000))
        return true;

    return decrease >= ksys::VFR::instance()->getDeltaFrame() * 20.0f;
}

void StaminaGaugePart::updateLayoutVisibility() {
    if (shouldShow()) {
        RuneMgr* rune_mgr = RuneMgr::instance();

        bool should_open;
        if ((rune_mgr->mEventFlags & RuneMgr::TelescopeScopeCancelled) &&
            !(rune_mgr->mStateFlags & RuneMgr::TelescopeActive)) {
            should_open = true;
        } else if ((rune_mgr->mEventFlags & RuneMgr::RuneActiveStateCancelled) &&
                   !(rune_mgr->mStateFlags & RuneMgr::RuneActive)) {
            should_open = rune_mgr->isSelectedRune(5);
        } else {
            should_open = false;
        }

        if (mLayout) {
            if (mLayout->mAnimState == 0 || mLayout->mAnimState == 3) {
                resyncToCurrentValue();
                mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
                onOpenHook();
            }

            if (should_open && !(mLayout && mLayout->mAnimState == 2))
                mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
        }
    } else {
        const bool should_close = isAppCameraModeActiveMaybe() || !isMainScreenHudVisible();

        if (mLayout && (mLayout->mAnimState == 1 || mLayout->mAnimState == 2))
            mLayout->startAnimCloseImpl_(false, false);
        if (should_close && mLayout && mLayout->mAnimState != 0)
            mLayout->startAnimCloseImpl_(false, true);
    }
}

// NON_MATCHING: the three tail calls that stop the colour animator are ordered differently and the
// middle one falls through to a shared epilogue instead of being a tail call of its own; the calls
// and values are identical.
void StaminaGaugePart::updatePlayerStateAnims() {
    act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();

    if (!player) {
        setShortageAnimAtMax(false);
        setStateAnimAtMax(false);
        if (mColorAnim)
            mColorAnim->StopAtMin();
        return;
    }

    // Read through the player link so that the call to the player's implementation goes through
    // the interface's virtual function, as it does in the original.
    ksys::act::PlayerLink* player_link = &player->mPlayerLink;
    setShortageAnimAtMax(player_link->isEnergyBelowTiredValue());
    setStateAnimAtMax(player->isStaminaExhausted());

    const s32 tired_state = player->getStaminaTiredState(-1.0f);
    if (!mColorAnim)
        return;

    if (tired_state == 1) {
        mColorAnim->Stop(1.0f);
    } else if (tired_state == 2) {
        mColorAnim->StopAtMax();
    } else {
        mColorAnim->StopAtMin();
    }
}

// NON_MATCHING: the frame range check is emitted as branches instead of conditional selects and the
// float registers are assigned in a different order; the arithmetic and the calls are identical.
void StaminaGaugePart::updateSpeedAnims(f32 value, f32 decrease) {
    if (mSpeedOnAnim)
        mSpeedOnAnim->StopAtMax();

    if (!mSpeedAnim)
        return;

    const f32 frame_size = static_cast<f32>(mSpeedAnim->GetFrameSize());

    // The speed animation has a frame per stamina unit of a wheel; wrap the value back into the
    // animator's frame range.
    f32 frame = value;
    if (value < 0.0f || value > frame_size) {
        frame = frame_size;
        if (value >= 1000.0f && value <= frame_size + 1000.0f)
            frame = value - 1000.0f;
        else if (value >= 2000.0f && value <= frame_size + 2000.0f)
            frame = value - 2000.0f;
    }

    const f32 delta_frame = ksys::VFR::instance()->getDeltaFrame();
    f32 rate;
    if (decrease >= delta_frame * 2.0f) {
        rate = sead::Mathf::min(frame_size, frame);
    } else if (decrease <= delta_frame * 0.4f) {
        rate = 0.0f;
    } else {
        const f32 t = (decrease - delta_frame * 0.4f) / (delta_frame * 2.0f - delta_frame * 0.4f);
        rate = sead::Mathf::min(frame_size * t, frame);
    }

    mSpeedAnim->Stop(rate);
}

void StaminaGaugePart::setPaneTranslate(const sead::Vector2f& translate) {
    if (!mLayout)
        return;

    nn::ui2d::Pane* pane = mLayout->GetPane();
    if (!pane)
        return;

    pane->SetPosition(nn::util::Float3{translate.x, translate.y, 0.0f});
}

void StaminaGaugePart::setPaneAlpha(u8 alpha) {
    if (!mLayout)
        return;

    nn::ui2d::Pane* pane = mLayout->GetPane();
    if (!pane)
        return;

    pane->SetAlpha(alpha);
}

void StaminaGaugePart::setPaneScale(f32 scale) {
    if (!mLayout)
        return;

    nn::ui2d::Pane* pane = mLayout->GetPane();
    if (!pane)
        return;

    pane->SetScale(nn::util::Float2{scale, scale});
}

void StaminaGaugePart::setStateAnimAtMax(bool at_max) {
    if (!mStateAnim)
        return;

    if (at_max)
        mStateAnim->StopAtMax();
    else
        mStateAnim->StopAtMin();
}

void StaminaGaugePart::setShortageAnimAtMax(bool at_max) {
    if (!mShortageAnim)
        return;

    if (at_max)
        mShortageAnim->StopAtMax();
    else
        mShortageAnim->StopAtMin();
}

void StaminaGaugePart::show(bool force, bool resync) {
    if (!mLayout)
        return;

    if (mLayout->mAnimState == 0 || mLayout->mAnimState == 3) {
        if (resync)
            resyncToCurrentValue();

        mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
        onOpenHook();
    }

    if (force && !(mLayout && mLayout->mAnimState == 2))
        mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
}

s32 StaminaGaugePart::getRingCount() const {
    s32 ring_count = 1;
    for (f32 value = mMaxValue; value > 1000.0f; value -= 1000.0f)
        ++ring_count;

    return ring_count;
}

void StaminaGaugePart::playDamageAnim() {
    mDamageAnim->PlayAuto(1.0f);
}

void StaminaGaugePart::playRecoverLoopAnim() {
    mRecoverLoopAnim->PlayAuto(1.0f);
}

bool StaminaGaugePart::isRecoverLoopAnimPlaying() const {
    return mRecoverLoopAnim->mRate != 0.0f;
}

f32 StaminaGaugePart::getRecoverLoopAnimFrame() const {
    return mRecoverLoopAnim->mFrame;
}

void StaminaGaugePart::stopRecoverLoopAnim(f32 frame) {
    mRecoverLoopAnim->Stop(frame);
}

void StaminaGaugePart::onUpdateHook() {}

void StaminaGaugePart::onOpenHook() {}

s32 StaminaGaugePart::getCapturePaneCount() const {
    return 0;
}

}  // namespace uking::ui
