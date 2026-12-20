#include "Game/UI/uiHeartGauge.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndUiSoundMgr.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

f32 lifeToHeartCount(s32 life) {
    return life * 0.25f;
}

s32 calcHeartCountFromQuarterLife(u32 quarter_life) {
    return sead::Mathf::ceil(quarter_life * 0.25f);
}

HeartGauge::HeartGauge() {
    mLayout = nullptr;

    mPinchAnim = nullptr;
    mBornAnim = nullptr;
    mDeadAnim = nullptr;
    mStarAnim = nullptr;
    mFullBornPane = nullptr;
    mWolfAnim = nullptr;
    mRecoverLoopAnim = nullptr;
    mDamageAnim = nullptr;
    mInOutPane = nullptr;

    mPrevMaxHearts = 30;
    mPrevDisplayedHearts = 30.0f;
    mPrevExtraHearts = 0;
    mPrevDisplayedValue = 30.0f;
    mDisplayedMaxHearts = 30;
    mDisplayedHearts = 30.0f;
    mExtraHearts = 0;
    mDisplayedValue = 30.0f;
    mTargetValue = 30.0f;
    mMinRate = 0.1f;
    mRateFactor = 0.2f;
    mAnimProgress = 0.0f;
    mRateMax = 15.0f;
    mAnimEnabled = true;
    mMaxHeartsIncreasing = false;
    mMaxHeartsDecreasing = false;
    mIsDemo = false;
    mTargetMaxHearts = 30;
    mSoundState = 0;
}

HeartGauge::~HeartGauge() = default;

// NON_MATCHING: codegen only. The compiler hoists the layout's pane lookup and the pane-find
// function out of the heart-pane loop and strength-reduces the loop index into a running pointer,
// so the loop body is scheduled differently. The calls and the values stored are identical.
void HeartGauge::init(eui::LayoutEx* layout, bool is_demo) {
    mLayout = layout;
    mPrevMaxHearts = 30;
    mPrevDisplayedHearts = 30.0f;
    mTargetMaxHearts = 30;
    mDisplayedMaxHearts = 30;
    mMinRate = 0.1f;
    mRateFactor = 0.2f;
    mRateMax = 15.0f;
    mPrevExtraHearts = 0;
    mPrevDisplayedValue = 30.0f;
    mMaxHeartsIncreasing = false;
    mMaxHeartsDecreasing = false;
    mSoundState = 0;
    mDisplayedHearts = 30.0f;
    mExtraHearts = 0;
    mDisplayedValue = 30.0f;
    mIsDemo = is_demo;
    mTargetValue = 30.0f;
    mAnimProgress = 0.0f;
    mAnimEnabled = true;

    layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);

    nn::ui2d::Pane* full_pane = layout->GetPane()->FindPaneByName("N_Full_00", true);
    mFullBornPane = layout->GetPane()->FindPaneByName("N_FullBorn_00", true);
    nn::ui2d::Pane* gauge_pane = layout->GetPane()->FindPaneByName("N_Gauge_00", true);

    full_pane->SetPosition(nn::util::Float3{{0.0f, 0.0f, 0.0f}});
    mFullBornPane->SetPosition(nn::util::Float3{{0.0f, 0.0f, 0.0f}});
    gauge_pane->SetPosition(nn::util::Float3{{0.0f, 0.0f, 0.0f}});

    mInOutPane = layout->GetPane()->FindPaneByName("N_InOut_00", true);

    mPinchAnim = layout->createUnbindedAnimatorWithAnimNumMultiple("Pinch", 0x20, true);
    mRecoverLoopAnim = layout->createUnbindedAnimatorWithAnimNumMultiple("RecoverLoop", 0x20, true);
    mDamageAnim = layout->createUnbindedAnimatorWithAnimNumMultiple("Damage", 0x20, true);

    for (s32 i = 0; i < 30; ++i) {
        sead::FormatFixedSafeString<16> name("N_Heart_%02d", i);
        HeartPane& heart = mHeartPanes[i];
        heart.mPane = layout->GetPane()->FindPaneByName(name.cstr(), true);

        if (i == 29) {
            full_pane->GetParent()->RemoveChild(full_pane);
            heart.mClonedPane = full_pane;
        } else {
            heart.mClonedPane = eui::ClonePaneTree(full_pane, layout, false);
        }
        heart.mPane->AppendChild(heart.mClonedPane);

        heart.mGaugeRatioAnim = layout->createUnbindedAnimator("FullGaugeRatio", true);
        heart.mGaugeRatioAnim->BindPane(heart.mClonedPane, true);
        heart.mGaugeRatioAnim->Stop(0.0f);
        heart.mStarAnim = layout->createUnbindedAnimator("Star", true);
        heart.mStarAnim->BindPane(heart.mClonedPane, true);
        heart.mStarAnim->Stop(0.0f);
        heart.mTraceColorAnim = layout->createUnbindedAnimator("TraceColor", false);
        heart.mTraceColorAnim->BindPane(heart.mClonedPane, true);
        mPinchAnim->BindPane(heart.mClonedPane, true);
        mRecoverLoopAnim->BindPane(heart.mClonedPane, true);
        mDamageAnim->BindPane(heart.mClonedPane, true);

        heart.mState = HeartPaneState::Full;
        heart.mIsExtraHeart = false;
        heart.mShowTrace = false;
        heart.mBornPane = nullptr;
        heart.mPartialPane = nullptr;
        heart.mPartialValue0 = 0.0f;
        heart.mPartialValue1 = 0.0f;
    }

    mFullBornPane->GetParent()->RemoveChild(mFullBornPane);

    mBornAnim = layout->createAnimatorAuto("Born", true);
    mDeadAnim = layout->createAnimatorAuto("Dead", true);
    mStarAnim = layout->createUnbindedAnimator("Star", true);
    mStarAnim->BindPane(mFullBornPane, true);

    for (s32 i = 0; i < 2; ++i) {
        PartialGaugePane& gauge = mPartialGaugePanes[i];
        if (i == 1) {
            gauge_pane->GetParent()->RemoveChild(gauge_pane);
            gauge.mPane = gauge_pane;
        } else {
            gauge.mPane = eui::ClonePaneTree(gauge_pane, layout, false);
        }
        gauge.mGaugeRatioAnim = layout->createUnbindedAnimator("GaugeRatio", false);
        gauge.mGaugeRatioAnim->BindPane(gauge.mPane, true);
        gauge.mTraceGaugeAnim = layout->createUnbindedAnimator("TraceGauge", false);
        gauge.mTraceGaugeAnim->BindPane(gauge.mPane, true);
        gauge.mTraceColorAnim = layout->createUnbindedAnimator("TraceColor", false);
        gauge.mTraceColorAnim->BindPane(gauge.mPane, true);
        gauge.mStarAnim = layout->createUnbindedAnimator("Star", false);
        gauge.mStarAnim->BindPane(gauge.mPane, true);
        mPinchAnim->BindPane(gauge.mPane, true);
        mRecoverLoopAnim->BindPane(gauge.mPane, true);
        mDamageAnim->BindPane(gauge.mPane, true);
        gauge.mHeartIndex = -1;
    }

    mDamageAnim->StopAtMax();
    mWolfAnim = layout->createAnimatorAuto("Wolf", true);
    mWolfAnim->Stop(is_demo ? 1.0f : 0.0f);
}

void HeartGauge::update(f32 dt) {
    animateValue(dt);
    updateHeartPanes();
}

// NON_MATCHING: codegen only. The compiler lays the shared sound-stop epilogue out right after the
// early exit instead of at the end of the function, so the early exit falls through it and the
// later paths branch back to it, and it orders the sound-state branches differently. The logic is
// identical.
void HeartGauge::animateValue(f32 dt) {
    if (mTargetValue != mDisplayedHearts) {
        if (mDisplayedValue == mDisplayedHearts)
            mAnimProgress = mRateMax;
        mDisplayedHearts = mTargetValue;
    }

    alignas(8) s32 is_demo = mIsDemo;

    if (mTargetValue == mDisplayedValue || !mAnimEnabled) {
        if (mSoundState != 0) {
            ksys::snd::SoundMgr::instance()->mUiSoundMgr->stopHeartUpSound(is_demo);
            mSoundState = 0;
        }
        return;
    }

    if (mAnimProgress > 0.0f) {
        sead::Mathf::chase(&mAnimProgress, 0.0f, dt);
        return;
    }

    const f32 diff = sead::Mathf::abs(mDisplayedValue - mTargetValue);
    const f32 step = sead::Mathf::max(mMinRate, diff * mRateFactor);

    if (mDisplayedValue < mTargetValue) {
        if (mSoundState == 1) {
            if (mDisplayedValue >= mTargetValue - static_cast<f32>(mExtraHearts)) {
                mSoundState = 2;
                ksys::snd::SoundMgr::instance()->mUiSoundMgr->emitExtraHeartUpSound(is_demo);
            }
        } else if (mSoundState == 0) {
            if (mDisplayedValue < mTargetValue - static_cast<f32>(mExtraHearts)) {
                mSoundState = 1;
                ksys::snd::SoundMgr::instance()->mUiSoundMgr->emitHeartUpSound(is_demo);
            } else {
                mSoundState = 2;
                ksys::snd::SoundMgr::instance()->mUiSoundMgr->emitExtraHeartUpSound(is_demo);
            }
        }
    }

    if (sead::Mathf::chase(&mDisplayedValue, mDisplayedHearts, step * dt)) {
        if (mSoundState != 0) {
            ksys::snd::SoundMgr::instance()->mUiSoundMgr->stopHeartUpSound(is_demo);
            mSoundState = 0;
        }
    }
}

// NON_MATCHING: codegen only. The compiler if-converts the pane-state decision tree and
// strength-reduces the loop index, so the branch structure and register allocation differ; the
// computed pane states and arguments are identical.
void HeartGauge::updateHeartPanes() {
    if (mDisplayedMaxHearts == mPrevMaxHearts && mDisplayedHearts == mPrevDisplayedHearts &&
        mExtraHearts == mPrevExtraHearts && mDisplayedValue == mPrevDisplayedValue &&
        !mMaxHeartsIncreasing && !mMaxHeartsDecreasing)
        return;

    s32 anim_index;
    if (mMaxHeartsIncreasing) {
        if (mBornAnim->mRate != 0.0f) {
            anim_index = mDisplayedMaxHearts - 1;
        } else if (mDisplayedMaxHearts >= mTargetMaxHearts) {
            mDisplayedMaxHearts = mTargetMaxHearts;
            mMaxHeartsIncreasing = false;
            anim_index = -1;
        } else {
            anim_index = mDisplayedMaxHearts;
            mDisplayedMaxHearts += 1;
            mBornAnim->PlayAuto(1.0f);
        }
    } else if (mMaxHeartsDecreasing) {
        if (mDeadAnim->mRate != 0.0f) {
            anim_index = mDisplayedMaxHearts;
        } else if (mDisplayedMaxHearts <= mTargetMaxHearts) {
            mDisplayedMaxHearts = mTargetMaxHearts;
            mMaxHeartsDecreasing = false;
            anim_index = -1;
        } else {
            mDisplayedMaxHearts -= 1;
            anim_index = mDisplayedMaxHearts;
            mDeadAnim->PlayAuto(1.0f);
        }
    } else {
        anim_index = -1;
    }

    const u32 prev_max_hearts = mPrevMaxHearts;
    const f32 displayed_hearts = mDisplayedHearts;
    const f32 displayed_value = mDisplayedValue;
    const s32 full_hearts = sead::Mathf::floor(displayed_hearts);
    const s32 value_hearts = sead::Mathf::floor(displayed_value);

    mPrevDisplayedHearts = displayed_hearts;
    mPrevDisplayedValue = displayed_value;

    const u32 max_hearts = sead::Mathu::max(prev_max_hearts, mDisplayedMaxHearts);
    u32 count = max_hearts;
    if (mMaxHeartsDecreasing && max_hearts < 30)
        count = max_hearts + 1;
    count = sead::Mathu::min(count, 30u);

    mPrevMaxHearts = mDisplayedMaxHearts;
    mPrevExtraHearts = mExtraHearts;

    const s32 diff = static_cast<s32>(
        (mMaxHeartsIncreasing || mMaxHeartsDecreasing ? mTargetMaxHearts : mDisplayedMaxHearts) -
        mExtraHearts);

    const f32 frac_hearts = displayed_hearts - static_cast<f32>(full_hearts);
    const f32 frac_value = displayed_value - static_cast<f32>(value_hearts);
    const bool both_zero = frac_value == 0.0f && frac_hearts == 0.0f;

    if (count == 0)
        return;

    for (s32 i = 0; i < count; ++i) {
        HeartPane& pane = mHeartPanes[i];
        const bool is_extra = i >= diff;
        HeartPaneState state;
        s32 index = i;
        bool show_trace = displayed_value < displayed_hearts;
        f32 value0 = 0.0f;
        f32 value1 = 0.0f;

        if (i == anim_index) {
            state = HeartPaneState::Born;
            show_trace = false;
        } else if (i >= mDisplayedMaxHearts) {
            state = HeartPaneState::Hidden;
            show_trace = false;
        } else if (displayed_value >= displayed_hearts) {
            show_trace = false;
            if (displayed_value == displayed_hearts) {
                if (i < full_hearts) {
                    state = HeartPaneState::Full;
                } else if (frac_hearts == 0.0f || i != full_hearts) {
                    state = HeartPaneState::Empty;
                } else {
                    state = HeartPaneState::Partial;
                    index = full_hearts;
                    value0 = frac_hearts;
                    value1 = frac_hearts;
                }
            } else if (!(i < value_hearts || (frac_value != 0.0f && i == value_hearts))) {
                state = HeartPaneState::Empty;
            } else if (i < full_hearts) {
                state = HeartPaneState::Full;
            } else if (!both_zero && i == value_hearts && i == full_hearts) {
                state = HeartPaneState::Partial;
                value0 = frac_value;
                value1 = frac_hearts;
            } else if (frac_hearts != 0.0f && i == full_hearts) {
                state = HeartPaneState::Partial;
                index = full_hearts;
                value0 = 1.0f;
                value1 = frac_hearts;
            } else if (frac_value == 0.0f || i != value_hearts) {
                state = HeartPaneState::EmptyTrace;
            } else {
                state = HeartPaneState::Partial;
                index = value_hearts;
                value0 = frac_value;
                value1 = 0.0f;
            }
        } else {
            show_trace = true;
            if (!(i < full_hearts || (frac_hearts != 0.0f && i == full_hearts))) {
                state = HeartPaneState::Empty;
            } else if (i < value_hearts) {
                state = HeartPaneState::Full;
            } else if (!both_zero && i == full_hearts && i == value_hearts) {
                state = HeartPaneState::Partial;
                value0 = frac_hearts;
                value1 = frac_value;
            } else if (frac_value != 0.0f && i == value_hearts) {
                state = HeartPaneState::Partial;
                index = value_hearts;
                value0 = 1.0f;
                value1 = frac_value;
            } else if (frac_hearts != 0.0f) {
                state = HeartPaneState::Partial;
                index = full_hearts;
                value0 = frac_hearts;
                value1 = 0.0f;
            } else {
                state = HeartPaneState::EmptyTrace;
            }
        }

        setHeartPaneState(&pane, index, state, is_extra, show_trace, value0, value1);
    }
}

void HeartGauge::setTargetValue(f32 value) {
    if (value >= 0.0f && value <= 100.0f)
        mTargetValue = value;
}

void HeartGauge::setDisplayedValue(f32 value) {
    mDisplayedValue = value;
}

void HeartGauge::setRateMax(f32 value) {
    if (value >= 0.0f)
        mRateMax = value;
}

// NON_MATCHING: codegen only. The common tail of the three cases is laid out directly after the
// non-animated case instead of after the decreasing case, so one branch is merged away and a
// couple of stores are ordered differently; the stores and values are identical.
void HeartGauge::setMaxHearts(s32 value, bool animate) {
    if (animate) {
        if (mDisplayedMaxHearts < value) {
            mMaxHeartsIncreasing = true;
            mMaxHeartsDecreasing = false;
            mTargetMaxHearts = value;
            return;
        }

        mMaxHeartsIncreasing = false;
        if (mDisplayedMaxHearts > value) {
            mMaxHeartsDecreasing = true;
            mTargetMaxHearts = value;
            return;
        }
    } else {
        mMaxHeartsIncreasing = false;
    }

    mMaxHeartsDecreasing = false;
    mTargetMaxHearts = value;
    mDisplayedMaxHearts = value;
}

void HeartGauge::setExtraHearts(s32 value) {
    mExtraHearts = value;
}

void HeartGauge::playDamageAnim() {
    mDamageAnim->PlayAuto(1.0f);
}

void HeartGauge::stopDamageAnimAtMax() {
    mDamageAnim->StopAtMax();
}

void HeartGauge::stopPinchAnimAtMax() {
    mPinchAnim->StopAtMax();
}

bool HeartGauge::isPinchAnimPlaying() {
    return mPinchAnim->mRate != 0.0f;
}

f32 HeartGauge::getPinchAnimFrame() {
    return mPinchAnim->mFrame;
}

void HeartGauge::playPinchAnimFromFrame(f32 frame) {
    mPinchAnim->PlayFromFrame(frame, eui::Animator::PlayType::Once, 1.0f);
}

void HeartGauge::playRecoverLoopAnim() {
    mRecoverLoopAnim->PlayAuto(1.0f);
}

bool HeartGauge::isRecoverLoopAnimPlaying() {
    return mRecoverLoopAnim->mRate != 0.0f;
}

void HeartGauge::stopRecoverLoopAnim(f32 frame) {
    mRecoverLoopAnim->Stop(frame);
}

void HeartGauge::stopHeartUpSoundIfPlaying() {
    alignas(8) s32 is_demo = mIsDemo;
    if (mSoundState != 0) {
        ksys::snd::SoundMgr::instance()->mUiSoundMgr->stopHeartUpSound(is_demo);
        mSoundState = 0;
    }
}

// NON_MATCHING: codegen only. The compiler strength-reduces and unrolls the search over the hearts
// that already hold the born pane, so that loop's shape differs and a couple of the surrounding
// loads are ordered differently; the logic is identical.
void HeartGauge::setHeartPaneState(HeartPane* pane, s32 index, HeartPaneState state,
                                   bool is_extra_heart, bool show_trace, f32 value0, f32 value1) {
    if (pane->mState == state && pane->mIsExtraHeart == is_extra_heart &&
        pane->mShowTrace == show_trace &&
        (state != HeartPaneState::Partial ||
         (pane->mPartialValue0 == value0 && pane->mPartialValue1 == value1)))
        return;

    pane->mState = state;
    pane->mIsExtraHeart = is_extra_heart;
    pane->mShowTrace = show_trace;
    pane->mPartialValue0 = value0;
    pane->mPartialValue1 = value1;

    if (state == HeartPaneState::Hidden) {
        if (pane->mClonedPane->GetParent() != nullptr)
            pane->mPane->RemoveChild(pane->mClonedPane);
        if (pane->mBornPane != nullptr) {
            pane->mPane->RemoveChild(pane->mBornPane);
            pane->mBornPane = nullptr;
        }
        if (pane->mPartialPane != nullptr) {
            pane->mPane->RemoveChild(pane->mPartialPane->mPane);
            pane->mPartialPane->mHeartIndex = -1;
            pane->mPartialPane = nullptr;
        }
        if (pane->mPane->GetParent() != nullptr)
            mInOutPane->RemoveChild(pane->mPane);
    } else {
        if (pane->mPane->GetParent() == nullptr)
            mInOutPane->AppendChild(pane->mPane);

        if (state == HeartPaneState::Partial) {
            if (pane->mClonedPane->GetParent() != nullptr)
                pane->mPane->RemoveChild(pane->mClonedPane);
            if (pane->mBornPane != nullptr) {
                pane->mPane->RemoveChild(pane->mBornPane);
                pane->mBornPane = nullptr;
            }
            if (pane->mPartialPane == nullptr) {
                PartialGaugePane* partial = acquirePartialPane(index);
                pane->mPane->AppendChild(partial->mPane);
                pane->mPartialPane = partial;
                partial->mHeartIndex = index;
            }
        } else if (state == HeartPaneState::Born) {
            if (pane->mClonedPane->GetParent() != nullptr)
                pane->mPane->RemoveChild(pane->mClonedPane);
            if (pane->mPartialPane != nullptr) {
                pane->mPane->RemoveChild(pane->mPartialPane->mPane);
                pane->mPartialPane->mHeartIndex = -1;
                pane->mPartialPane = nullptr;
            }
            if (pane->mBornPane == nullptr) {
                if (mFullBornPane->GetParent() != nullptr) {
                    for (s32 i = 0; i < 30; ++i) {
                        HeartPane& other = mHeartPanes[i];
                        if (other.mBornPane != nullptr) {
                            other.mPane->RemoveChild(other.mBornPane);
                            other.mBornPane = nullptr;
                            break;
                        }
                    }
                }
                pane->mPane->AppendChild(mFullBornPane);
                pane->mBornPane = mFullBornPane;
            }
        } else {
            if (pane->mClonedPane->GetParent() == nullptr)
                pane->mPane->AppendChild(pane->mClonedPane);
            if (pane->mBornPane != nullptr) {
                pane->mPane->RemoveChild(pane->mBornPane);
                pane->mBornPane = nullptr;
            }
            if (pane->mPartialPane != nullptr) {
                pane->mPane->RemoveChild(pane->mPartialPane->mPane);
                pane->mPartialPane->mHeartIndex = -1;
                pane->mPartialPane = nullptr;
            }
        }
    }

    switch (state) {
    case HeartPaneState::Empty:
        pane->mGaugeRatioAnim->Stop(1.0f);
        pane->mTraceColorAnim->nn::ui2d::AnimTransform::SetEnabled(false);
        pane->mTraceColorAnim->mRate = 0.0f;
        pane->mStarAnim->Stop(is_extra_heart ? 1.0f : 0.0f);
        break;
    case HeartPaneState::Full:
        pane->mGaugeRatioAnim->Stop(0.0f);
        pane->mTraceColorAnim->nn::ui2d::AnimTransform::SetEnabled(false);
        pane->mTraceColorAnim->mRate = 0.0f;
        pane->mStarAnim->Stop(is_extra_heart ? 1.0f : 0.0f);
        break;
    case HeartPaneState::EmptyTrace:
        pane->mGaugeRatioAnim->Stop(0.0f);
        pane->mTraceColorAnim->Stop(show_trace ? 1.0f : 0.0f);
        pane->mStarAnim->Stop(is_extra_heart ? 1.0f : 0.0f);
        break;
    case HeartPaneState::Partial: {
        PartialGaugePane* partial = pane->mPartialPane;
        partial->mGaugeRatioAnim->Stop((1.0f - value0) * 100.0f);
        partial->mTraceGaugeAnim->Stop((1.0f - value1) * 100.0f);
        partial->mTraceColorAnim->Stop(show_trace ? 1.0f : 0.0f);
        partial->mStarAnim->Stop(is_extra_heart ? 1.0f : 0.0f);
        break;
    }
    case HeartPaneState::Born:
        mStarAnim->Stop(is_extra_heart ? 1.0f : 0.0f);
        break;
    default:
        break;
    }
}

// NON_MATCHING: codegen only. The compiler folds the constant pane indices of the two free-pane
// cases into direct address additions instead of using the shared indexed address computation of
// the original; the returned pane and the clearing call are identical.
HeartGauge::PartialGaugePane* HeartGauge::acquirePartialPane(s32 index) {
    const s32 first_index = mPartialGaugePanes[0].mHeartIndex;
    if (first_index == -1)
        return &mPartialGaugePanes[0];

    const s32 second_index = mPartialGaugePanes[1].mHeartIndex;
    if (second_index == -1)
        return &mPartialGaugePanes[1];

    s32 other_index;
    u32 pane_sel;
    if (first_index > index) {
        other_index = first_index;
        pane_sel = 0;
    } else {
        if (second_index <= index)
            return nullptr;
        other_index = second_index;
        pane_sel = 1;
    }

    PartialGaugePane* result = &mPartialGaugePanes[pane_sel];
    const s32 pane_index = static_cast<u32>(other_index) < 30 ? other_index : 0;
    setHeartPaneState(&mHeartPanes[pane_index], other_index, HeartPaneState::Hidden, false, false,
                      0.0f, 0.0f);
    return result;
}

}  // namespace uking::ui
