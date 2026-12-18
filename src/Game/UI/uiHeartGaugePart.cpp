#include "Game/UI/uiHeartGaugePart.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiHeartGauge.h"
#include "Game/UI/uiHeartGaugeState.h"
#include "Game/UI/uiScreenMainScreen.h"
#include "Game/UI/uiScreenPauseMenuInfo.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::ui {

/// The screens that own a heart gauge part.
static constexpr s32 sMainScreenId = 37;
static constexpr s32 sPauseMenuInfoScreenId = 47;

HeartGaugePart::HeartGaugePart()
    : mGauge(nullptr), mState(nullptr), mInitialized(false), mAlertState(0), mTimer(1.0f) {}

HeartGaugePart::~HeartGaugePart() = default;

void HeartGaugePart::init(sead::Heap* heap, eui::LayoutEx* layout) {
    if (!layout)
        return;

    mGauge = new (heap, 8) HeartGauge();
    mGauge->init(layout, false);
    mGauge->mAnimEnabled = true;
    mState = HeartGaugeState::instance();
    layout->startAnimCloseImpl_(false, true);
    initDurationTimerSeconds(&mTimer, 0.3f);
}

// NON_MATCHING: codegen only. The compiler reuses the state value it already read for the second
// comparison instead of reading it again, which makes the function four bytes shorter; the
// checks, the branches and the calls are identical.
void HeartGaugePart::update(f32 dt) {
    if (!mState)
        return;
    if (!mGauge)
        return;

    if (mState->mFlags & HeartGaugeState::Flag_Refresh) {
        refresh(dt, false);
        return;
    }

    if (mGauge->mLayout->mAnimState == 0 || mGauge->mLayout->mAnimState == 3)
        return;

    bool animate_max_hearts = true;
    if (mInitialized) {
        if (mState->mState == HeartGaugeState::State::None)
            return;

        if ((mState->mState == HeartGaugeState::State::Normal ||
             mState->mState == HeartGaugeState::State::EventDemo) &&
            !(mState->mFlags & HeartGaugeState::Flag_ExtraLifeIncreased)) {
            if (mState->mFlags & HeartGaugeState::Flag_ExtraLifeChanged) {
                mAlertState = 1;
            } else if (mAlertState == 1) {
                if (mGauge->mDisplayedValue == mGauge->mTargetValue) {
                    mAlertState = 2;
                    resetDurationTimer(&mTimer);
                }
            } else if (mAlertState == 2) {
                if (updateDurationTimerAndCheckEnded(&mTimer)) {
                    mAlertState = 0;
                    animate_max_hearts = false;
                }
            }
        } else if (mAlertState != 0) {
            mAlertState = 0;
            animate_max_hearts = false;
        }
    }

    updateLifeValue(true);
    updateMaxHearts(animate_max_hearts);

    if (mState->mFlags &
        (HeartGaugeState::Flag_LifeDecreased | HeartGaugeState::Flag_LifeIncreased))
        mGauge->playDamageAnim();

    updateHeartAlert();

    if (!mInitialized) {
        if (mState->mFlags & HeartGaugeState::Flag_PlayRecoverLoop) {
            mGauge->playRecoverLoopAnim();
        } else if (!(mState->mFlags & HeartGaugeState::Flag_KeepRecoverLoop)) {
            if (mGauge->isRecoverLoopAnimPlaying())
                mGauge->stopRecoverLoopAnim(0.0f);
        }
    }

    if (mGauge)
        mGauge->update(dt);

    if (!mInitialized)
        return;

    switch (mState->mState) {
    case HeartGaugeState::State::WaitForGaugeMaxLifeWithExtra:
    case HeartGaugeState::State::WaitForGaugeLife:
    case HeartGaugeState::State::WaitForGaugeExtraHearts:
        break;
    case HeartGaugeState::State::ApplyLifeChange:
        if (!mGauge || mGauge->mDisplayedValue == mGauge->mTargetValue)
            break;
        return;
    case HeartGaugeState::State::WaitForGaugeAfterMaxLife:
        if (mGauge->mMaxHeartsIncreasing || mGauge->mMaxHeartsDecreasing)
            return;
        break;
    case HeartGaugeState::State::EventDemo:
        if (mGauge && mGauge->mDisplayedValue != mGauge->mTargetValue)
            return;
        if (mAlertState != 0)
            return;
        break;
    default:
        return;
    }
    mState->mAnimFinished = true;
}

void HeartGaugePart::refresh(f32 dt, bool keep_anim) {
    if (!mGauge)
        return;
    if (!mState)
        return;

    mAlertState = 0;
    updateLifeValue(false);

    const s32 max_hearts = sead::Mathi::min(calcHeartCountFromQuarterLife(mState->mMaxLife), 30);
    mGauge->setMaxHearts(max_hearts, false);

    if (mState->mFlags &
        (HeartGaugeState::Flag_LifeDecreased | HeartGaugeState::Flag_LifeIncreased))
        mGauge->playDamageAnim();
    else
        mGauge->stopDamageAnimAtMax();

    if (!mInitialized) {
        if (mState->mFlags & HeartGaugeState::Flag_PlayRecoverLoop) {
            mGauge->playRecoverLoopAnim();
        } else if (!(mState->mFlags & HeartGaugeState::Flag_KeepRecoverLoop)) {
            if (mGauge->isRecoverLoopAnimPlaying())
                mGauge->stopRecoverLoopAnim(0.0f);
        }
    }

    if (mState->mFlags & HeartGaugeState::Flag_HeartAlert) {
        if (keep_anim) {
            f32 frame = 0.0f;
            if (mInitialized) {
                if (auto* screen = sead::DynamicCast<ScreenPauseMenuInfo>(
                        eui::ScreenMgr::instance()->getScreen(sPauseMenuInfoScreenId)))
                    frame = screen->getHeartGaugePinchAnimFrame();
            } else {
                if (auto* screen = sead::DynamicCast<ScreenMainScreen>(
                        eui::ScreenMgr::instance()->getScreen(sMainScreenId)))
                    frame = screen->getHeartGaugePinchAnimFrame();
            }
            mGauge->playPinchAnimFromFrame(frame);
        } else {
            updateHeartAlert();
        }
    } else {
        mGauge->stopPinchAnimAtMax();
    }

    if (mGauge)
        mGauge->update(dt);
}

void HeartGaugePart::updateLifeValue(bool animate) {
    mGauge->setTargetValue(lifeToHeartCount(static_cast<s32>(mState->mLife)));

    if (!animate || (mState->mFlags & HeartGaugeState::Flag_ExtraLifeIncreased))
        mGauge->setDisplayedValue(mGauge->mTargetValue);

    if (mAlertState == 0)
        mGauge->setExtraHearts(calcHeartCountFromQuarterLife(mState->mExtraLife));

    if (mInitialized)
        return;

    if (mState->mFlags & HeartGaugeState::Flag_LifeIncreased) {
        mGauge->mAnimEnabled = true;
    } else if (mGauge->mAnimEnabled && mGauge->mDisplayedValue == mGauge->mTargetValue) {
        mGauge->mAnimEnabled = false;
        clearHeartGaugePreviewFlagsMaybe(mState);
    }

    if (!(mState->mFlags & HeartGaugeState::Flag_PreviewChanged))
        return;
    if (!mGauge->mAnimEnabled)
        clearHeartGaugePreviewFlagsMaybe(mState);
}

void HeartGaugePart::updateMaxHearts(bool animate) {
    const s32 max_hearts = sead::Mathi::min(calcHeartCountFromQuarterLife(mState->mMaxLife), 30);

    if (!animate) {
        mGauge->setMaxHearts(max_hearts, false);
        return;
    }

    if (mState->mFlags & HeartGaugeState::Flag_MaxLifeIncreased) {
        mGauge->setMaxHearts(max_hearts, true);
        mGauge->setDisplayedValue(mGauge->mTargetValue);
        if (mInitialized)
            mGauge->mLayout->mScreen->invokeSoundLink2Event_("mc_HeartMaxUp");
    } else if (mState->mFlags & HeartGaugeState::Flag_MaxLifeDecreased) {
        mGauge->setMaxHearts(max_hearts, true);
        if (mInitialized)
            mGauge->mLayout->mScreen->invokeSoundLink2Event_("mc_HeartMaxDown");
    } else if (mState->mFlags & HeartGaugeState::Flag_MaxLifeChanged) {
        mGauge->setMaxHearts(max_hearts, false);
    }
}

void HeartGaugePart::updateHeartAlert() {
    if (mGauge->isPinchAnimPlaying())
        return;
    if (!(mState->mFlags & HeartGaugeState::Flag_HeartAlert))
        return;

    playHeartGaugePinchAnim(mGauge);

    if (mState->mHeartAlertSoundPlayed) {
        if (!act::isPlayingOneHitObliteratorQuest())
            ksys::ui::playSound("mc_HeartAlert_S", nullptr);
    } else {
        ksys::ui::playSound("mc_HeartAlert_L", nullptr);
        mState->mHeartAlertSoundPlayed = true;
    }

    if (!mInitialized)
        return;

    if (auto* screen = sead::DynamicCast<ScreenMainScreen>(
            eui::ScreenMgr::instance()->getScreen(sMainScreenId)))
        screen->notifyPlayerLowHeart();
}

void HeartGaugePart::open(bool keep_anim) {
    if (!mGauge)
        return;

    eui::LayoutEx* layout = mGauge->mLayout;
    if (keep_anim) {
        if (layout->mAnimState != 0 && layout->mAnimState != 3)
            return;
        layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
    } else {
        layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
    }

    if (!mInitialized)
        mGauge->mAnimEnabled = false;
}

void HeartGaugePart::close(bool keep_anim) {
    if (!mGauge)
        return;

    eui::LayoutEx* layout = mGauge->mLayout;
    if (keep_anim) {
        if (layout->mAnimState != 1 && layout->mAnimState != 2)
            return;
        layout->startAnimCloseImpl_(false, false);
    } else {
        layout->startAnimCloseImpl_(false, true);
    }

    mGauge->setDisplayedValue(mGauge->mTargetValue);
    mGauge->update(1.0f);
}

bool HeartGaugePart::isOpened() const {
    if (!mGauge)
        return false;
    return mGauge->mLayout->mAnimState == 2;
}

void HeartGaugePart::finishPendingAnim(f32 dt) {
    if (!mGauge)
        return;
    if (!mGauge->mAnimEnabled)
        return;

    mGauge->setDisplayedValue(mGauge->mTargetValue);
    mGauge->mAnimEnabled = false;
    mGauge->update(dt);
}

f32 HeartGaugePart::getPinchAnimFrame() {
    if (!mGauge)
        return 0.0f;
    return mGauge->getPinchAnimFrame();
}

}  // namespace uking::ui
