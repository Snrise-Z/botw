#include "Game/UI/uiMainScreenTempMeterPart.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadMemUtil.h>

#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

// NON_MATCHING: codegen only: the original schedules two of the state stores before the block
// clear and orders the remaining stores slightly differently; the stored values are identical.
MainScreenTempMeterPart::MainScreenTempMeterPart(eui::LayoutEx* owner) : PartBase(owner) {
    sead::MemUtil::fillZero(&mPosAnimator, 0x64);

    mHotLayout = nullptr;
    mColdLayout = nullptr;
    mGaugeTracingEnabled = false;
    mTemperature = 0.0f;
    mHeatResist = 0.0f;
    mColdResist = 0.0f;
    mPlayerState = 0;
    mHotColdIndicator = 2;
    mGaugeState = 0;
    mDirtyFlags = 0;
    mPrevTemperature = 0.0f;
    mPrevHeatResist = 0.0f;
    mPrevColdResist = 0.0f;
    mPrevPlayerState = 0;
    mPrevHotColdIndicator = 2;
    mPrevGaugeState = 0;
    mGaugeAnimActive = false;
    mGaugeAnimTarget = 0.0f;
}

MainScreenTempMeterPart::~MainScreenTempMeterPart() = default;

// NON_MATCHING: codegen only: the resistance thresholds are converted and the floor expansion is
// scheduled differently, but the computed values are identical.
void MainScreenTempMeterPart::init() {
    mPosAnimator = mLayout->createAnimatorAuto("Pos", false);
    mCursorOffAnimator = mLayout->createAnimatorAuto("CursorOff", false);
    mFireAnimator = mLayout->createAnimatorAuto("Fire", false);
    mFireOutAnimator = mLayout->createAnimatorAuto("FireOut", false);
    mIceAnimator = mLayout->createAnimatorAuto("Ice", false);
    mIceOutAnimator = mLayout->createAnimatorAuto("IceOut", false);

    if (mPosAnimator) {
        const s32 frame_size = mPosAnimator->GetFrameSize();
        mGaugeFrameStep = static_cast<f32>(frame_size) / 3.0f;
        const s32 hot = sead::Mathi::clamp(sead::Mathf::floor(getResistHotVal(0)), -40, 80);
        mHotGaugeScale = mGaugeFrameStep / static_cast<f32>(80 - hot);
        mNormalGaugeScale =
            mGaugeFrameStep /
            static_cast<f32>(sead::Mathi::clamp(sead::Mathf::floor(getResistHotVal(0)), -40, 80) -
                             sead::Mathi::clamp(sead::Mathf::floor(getResistColdVal(0)), -40, 80));
        const s32 cold = sead::Mathi::clamp(sead::Mathf::floor(getResistColdVal(0)), -40, 80);
        mColdGaugeScale = mGaugeFrameStep / static_cast<f32>(cold + 40);
    }

    if (mCursorOffAnimator)
        mCursorOffHalfFrame = static_cast<f32>(mCursorOffAnimator->GetFrameSize()) * 0.5f;

    mHotLayout = mLayout->findPartsLayout("Pa_Hot_00");
    mColdLayout = mLayout->findPartsLayout("Pa_Cold_00");
}

void MainScreenTempMeterPart::initGaugePanes(eui::TraceGaugeControl* hot_gauge,
                                             eui::TraceGaugeControl* cold_gauge,
                                             bool tracing_enabled) {
    mHotGauge = hot_gauge;
    mColdGauge = cold_gauge;

    if (mHotGauge)
        mHotGauge->mTracingEnabled = tracing_enabled;
    if (mColdGauge)
        mColdGauge->mTracingEnabled = tracing_enabled;

    mGaugeTracingEnabled = tracing_enabled;
}

// NON_MATCHING: codegen only: the branch layout, register allocation and the reloading of the
// gauge values differ; the logic is identical.
void MainScreenTempMeterPart::update() {
    if (mState == 0)
        return;
    if (static_cast<u32>(mState - 2) <= 4 && (mState & 1) == 0)
        return;

    if (!mGaugeTracingEnabled) {
        if (mHotGaugeTraceState == 2) {
            if (mHotGauge->mTracingValue <= mHotGaugeTraceTarget) {
                mHotGauge->setTracingValue(mHotGaugeTraceTarget);
                mHotGaugeTraceState = 0;
                mHotGaugeTraceTarget = 0.0f;
                mHotGauge->mTracingEnabled = false;
            }
        } else if (mHotGaugeTraceState == 1) {
            if (mHotGauge->mTracingValue >= mHotGaugeTraceTarget) {
                mHotGauge->setTracingValue(mHotGaugeTraceTarget);
                mHotGaugeTraceState = 0;
                mHotGaugeTraceTarget = 0.0f;
                mHotGauge->mTracingEnabled = false;
            }
        }

        if (mColdGaugeTraceState == 1) {
            if (mColdGauge->mTracingValue >= mColdGaugeTraceTarget) {
                mColdGauge->setTracingValue(mColdGaugeTraceTarget);
                mColdGaugeTraceState = 0;
                mColdGaugeTraceTarget = 0.0f;
                mColdGauge->mTracingEnabled = false;
            }
        } else if (mColdGaugeTraceState == 2) {
            if (mColdGauge->mTracingValue <= mColdGaugeTraceTarget) {
                mColdGauge->setTracingValue(mColdGaugeTraceTarget);
                mColdGaugeTraceState = 0;
                mColdGaugeTraceTarget = 0.0f;
                mColdGauge->mTracingEnabled = false;
            }
        }
    }

    if (mDirtyFlags != 0) {
        const bool immediate = (mDirtyFlags & 0x20) != 0;
        if (mDirtyFlags & 0x1)
            applyTemperature(mTemperature, immediate);
        if (mDirtyFlags & 0x2)
            applyHeatColdResist(mHeatResist, mColdResist, immediate);
        if (mDirtyFlags & 0x4)
            applyPlayerState(mPlayerState, immediate);
        if (mDirtyFlags & 0x8)
            applyHotColdIndicator(mHotColdIndicator, immediate);

        if (!immediate && (mDirtyFlags & 0x10)) {
            if (mHotGauge) {
                const f32 gauge_value = mHotGauge->mGaugeValue;
                const f32 tracing_value = mHotGauge->mTracingValue;
                const f32 diff = gauge_value - tracing_value;
                if (diff > 0.01f || diff < -0.01f) {
                    mHotGaugeTraceState = gauge_value < tracing_value ? 2 : 1;
                    mHotGaugeTraceTarget = gauge_value;
                    mHotGauge->mTracingEnabled = true;
                }
            }
            if (mColdGauge) {
                const f32 gauge_value = mColdGauge->mGaugeValue;
                const f32 tracing_value = mColdGauge->mTracingValue;
                const f32 diff = gauge_value - tracing_value;
                if (diff > 0.01f || diff < -0.01f) {
                    mColdGaugeTraceState = gauge_value < tracing_value ? 2 : 1;
                    mColdGaugeTraceTarget = gauge_value;
                    mColdGauge->mTracingEnabled = true;
                }
            }
        }

        mDirtyFlags = 0;
    }

    if (mGaugeAnimActive) {
        f32 frame = mPosAnimator->mFrame;
        const bool done = approachFloatByFrameRate(static_cast<ScreenEx*>(mOwnerScreen), &frame,
                                                   mGaugeAnimTarget, 0.28f, 10.0f, 0.5f) != 0.0f;
        mPosAnimator->Stop(frame);
        if (done)
            mGaugeAnimActive = false;
    }

    if (mCursorOffAnimator && mCursorOffAnimator->mRate != 0.0f && mPrevGaugeState == 0) {
        const f32 frame = mCursorOffAnimator->mFrame;
        if (mCursorOffAnimator->mRate > 0.0f) {
            if (frame >= mCursorOffHalfFrame)
                mCursorOffAnimator->Stop(mCursorOffHalfFrame);
        } else if (frame <= mCursorOffHalfFrame) {
            mCursorOffAnimator->Stop(mCursorOffHalfFrame);
        }
    }
}

// NON_MATCHING: codegen only: the floor expansion and register allocation differ; the control flow
// and the values are identical.
void MainScreenTempMeterPart::applyTemperature(f32 temperature, bool immediate) {
    if (!mPosAnimator)
        return;
    if (!mCursorOffAnimator)
        return;

    if (immediate || mPrevGaugeState != mGaugeState) {
        if (mGaugeState == 2) {
            if (immediate || mPrevGaugeState == 1)
                mCursorOffAnimator->StopAtMax();
            else
                mCursorOffAnimator->PlayFromCurrent(eui::Animator::Once, 1.0f);
        } else if (mGaugeState == 1) {
            if (immediate || mPrevGaugeState == 2)
                mCursorOffAnimator->StopAtMin();
            else
                mCursorOffAnimator->PlayFromCurrent(eui::Animator::Once, -1.0f);
        } else if (immediate) {
            mCursorOffAnimator->Stop(mCursorOffHalfFrame);
        } else {
            mCursorOffAnimator->PlayFromCurrent(eui::Animator::Once,
                                                mPrevGaugeState == 1 ? 1.0f : -1.0f);
        }
        mPrevGaugeState = mGaugeState;
    }

    if (!immediate) {
        const f32 diff = temperature - mPrevTemperature;
        if (diff <= 0.0001f && diff >= -0.0001f)
            return;
    }

    const s32 temp = sead::Mathi::clamp(sead::Mathf::floor(temperature), -40, 80);
    const s32 hot = sead::Mathi::clamp(sead::Mathf::floor(getResistHotVal(0)), -40, 80);
    const s32 cold = sead::Mathi::clamp(sead::Mathf::floor(getResistColdVal(0)), -40, 80);

    f32 gauge;
    if (temp > hot) {
        // The original refreshes the resistance thresholds in this branch.
        const s32 branch_hot = sead::Mathi::clamp(sead::Mathf::floor(getResistHotVal(0)), -40, 80);
        sead::Mathi::clamp(sead::Mathf::floor(getResistColdVal(0)), -40, 80);
        gauge = static_cast<f32>(80 - branch_hot + (branch_hot - temp)) * mHotGaugeScale;
    } else if (temp < cold) {
        gauge = 2.0f * mGaugeFrameStep + static_cast<f32>(cold - temp) * mColdGaugeScale;
    } else {
        const s32 branch_hot = sead::Mathi::clamp(sead::Mathf::floor(getResistHotVal(0)), -40, 80);
        const s32 branch_cold =
            sead::Mathi::clamp(sead::Mathf::floor(getResistColdVal(0)), -40, 80);
        gauge =
            mGaugeFrameStep +
            static_cast<f32>(branch_hot - (temp - branch_cold) - branch_cold) * mNormalGaugeScale;
    }

    if (immediate) {
        if (mGaugeAnimActive)
            mGaugeAnimTarget = gauge;
        else
            mPosAnimator->Stop(gauge);
    } else {
        mGaugeAnimActive = sead::Mathf::abs(mPosAnimator->mFrame - gauge) > 0.5f;
        if (mGaugeAnimActive)
            mGaugeAnimTarget = gauge;
        else
            mPosAnimator->Stop(gauge);
    }

    mPrevTemperature = temperature;
}

// NON_MATCHING: codegen only: the floor expansion, stack slots and register allocation differ; the
// control flow and the values are identical.
void MainScreenTempMeterPart::applyHeatColdResist(f32 heat_resist, f32 cold_resist,
                                                  bool immediate) {
    if (immediate) {
        const s32 heat = static_cast<s32>(heat_resist);
        const s32 hot_threshold =
            sead::Mathi::clamp(sead::Mathf::floor(getResistHotVal(0)), -40, 80);
        f32 hot_gauge;
        if (heat <= hot_threshold) {
            hot_gauge = 0.0f;
        } else {
            calcGaugePercent(static_cast<f32>(heat - hot_threshold),
                             static_cast<f32>(80 - hot_threshold), &hot_gauge);
        }
        if (mHotGauge) {
            mHotGauge->setGaugeValue(hot_gauge);
            mHotGauge->setTracingValue(hot_gauge);
            mHotGaugeTraceState = 0;
            mHotGaugeTraceTarget = 0.0f;
            if (!mGaugeTracingEnabled)
                mHotGauge->mTracingEnabled = false;
        }

        const s32 cold = static_cast<s32>(cold_resist);
        const s32 cold_threshold =
            sead::Mathi::clamp(sead::Mathf::floor(getResistColdVal(0)), -40, 80);
        f32 cold_gauge;
        if (cold >= cold_threshold) {
            cold_gauge = 0.0f;
        } else {
            calcGaugePercent(static_cast<f32>(cold_threshold - cold), 40.0f, &cold_gauge);
        }
        if (mColdGauge) {
            mColdGauge->setGaugeValue(cold_gauge);
            mColdGauge->setTracingValue(cold_gauge);
            mColdGaugeTraceState = 0;
            mColdGaugeTraceTarget = 0.0f;
            if (!mGaugeTracingEnabled)
                mColdGauge->mTracingEnabled = false;
        }
    } else {
        if (!(heat_resist - mPrevHeatResist <= 0.0001f &&
              heat_resist - mPrevHeatResist >= -0.0001f)) {
            const s32 heat = static_cast<s32>(heat_resist);
            const s32 hot_threshold =
                sead::Mathi::clamp(sead::Mathf::floor(getResistHotVal(0)), -40, 80);
            f32 hot_gauge;
            if (heat <= hot_threshold) {
                hot_gauge = 0.0f;
            } else {
                calcGaugePercent(static_cast<f32>(heat - hot_threshold),
                                 static_cast<f32>(80 - hot_threshold), &hot_gauge);
            }
            if (mHotGauge) {
                if (!mGaugeTracingEnabled && mHotGaugeTraceState != 0) {
                    mHotGaugeTraceState = 0;
                    mHotGaugeTraceTarget = 0.0f;
                    mHotGauge->mTracingEnabled = false;
                    mHotGauge->setTracingValue(mHotGauge->mGaugeValue);
                }
                mHotGauge->setGaugeValue(hot_gauge);
            }
        }

        if (!(cold_resist - mPrevColdResist <= 0.0001f &&
              cold_resist - mPrevColdResist >= -0.0001f)) {
            const s32 cold = static_cast<s32>(cold_resist);
            const s32 cold_threshold =
                sead::Mathi::clamp(sead::Mathf::floor(getResistColdVal(0)), -40, 80);
            f32 cold_gauge;
            if (cold >= cold_threshold) {
                cold_gauge = 0.0f;
            } else {
                calcGaugePercent(static_cast<f32>(cold_threshold - cold), 40.0f, &cold_gauge);
            }
            if (mColdGauge) {
                if (!mGaugeTracingEnabled && mColdGaugeTraceState != 0) {
                    mColdGaugeTraceState = 0;
                    mColdGaugeTraceTarget = 0.0f;
                    mColdGauge->mTracingEnabled = false;
                    mColdGauge->setTracingValue(mColdGauge->mGaugeValue);
                }
                mColdGauge->setGaugeValue(cold_gauge);
            }
        }
    }

    mPrevHeatResist = heat_resist;
    mPrevColdResist = cold_resist;
}

// NON_MATCHING: codegen only: the immediate and previous-state branches are laid out and
// scheduled differently; the calls are the same.
void MainScreenTempMeterPart::applyPlayerState(s32 state, bool immediate) {
    if (immediate) {
        if (state == 1) {
            if (mIceOutAnimator)
                mIceOutAnimator->StopAtMax();
            if (mFireAnimator)
                mFireAnimator->StopAtMax();
        } else if (state == 2) {
            if (mFireOutAnimator)
                mFireOutAnimator->StopAtMax();
            if (mIceAnimator)
                mIceAnimator->StopAtMax();
        } else {
            if (mFireOutAnimator)
                mFireOutAnimator->StopAtMax();
            if (mIceOutAnimator)
                mIceOutAnimator->StopAtMax();
        }
        mPrevPlayerState = state;
        return;
    }

    if (mPrevPlayerState == state)
        return;

    if (mPrevPlayerState == 2) {
        if (mIceOutAnimator)
            mIceOutAnimator->PlayAuto(1.0f);
    } else if (mPrevPlayerState == 1) {
        if (mFireOutAnimator)
            mFireOutAnimator->PlayAuto(1.0f);
    }

    if (state == 2) {
        if (mIceAnimator)
            mIceAnimator->PlayAuto(1.0f);
    } else if (state == 1) {
        if (mFireAnimator)
            mFireAnimator->PlayAuto(1.0f);
    }

    mPrevPlayerState = state;
}

// NON_MATCHING: codegen only: the parts layout pointers are selected before or after they are
// loaded and the branches are scheduled differently; the calls are the same.
void MainScreenTempMeterPart::applyHotColdIndicator(s32 indicator, bool immediate) {
    if (!immediate && mPrevHotColdIndicator == indicator)
        return;

    if (indicator == 2) {
        if (mHotLayout) {
            if (immediate)
                mHotLayout->startAnimCloseImpl_(false, true);
            else if (mHotLayout->mAnimState == 1 || mHotLayout->mAnimState == 2)
                mHotLayout->startAnimCloseImpl_(false, false);
        }
        if (mColdLayout) {
            if (immediate)
                mColdLayout->startAnimCloseImpl_(false, true);
            else if (mColdLayout->mAnimState == 1 || mColdLayout->mAnimState == 2)
                mColdLayout->startAnimCloseImpl_(false, false);
        }
    } else {
        eui::LayoutEx* open_layout = indicator == 1 ? mColdLayout : mHotLayout;
        eui::LayoutEx* close_layout = indicator == 1 ? mHotLayout : mColdLayout;

        if (open_layout) {
            if (immediate)
                open_layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1),
                                                true);
            else if (open_layout->mAnimState == 0 || open_layout->mAnimState == 3)
                open_layout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0),
                                                true);
        }
        if (close_layout) {
            if (immediate)
                close_layout->startAnimCloseImpl_(false, true);
            else if (close_layout->mAnimState == 1 || close_layout->mAnimState == 2)
                close_layout->startAnimCloseImpl_(false, false);
        }
    }

    mPrevHotColdIndicator = indicator;
}

// NON_MATCHING: codegen only: the inlined apply helpers and their register allocation differ.
void MainScreenTempMeterPart::onOpenStart() {
    if (mDirtyFlags == 0)
        return;

    if (mDirtyFlags & 0x1)
        applyTemperature(mTemperature, true);
    if (mDirtyFlags & 0x2)
        applyHeatColdResist(mHeatResist, mColdResist, true);
    if (mDirtyFlags & 0x4)
        applyPlayerState(mPlayerState, true);
    if (mDirtyFlags & 0x8)
        applyHotColdIndicator(mHotColdIndicator, true);

    mDirtyFlags = 0;
}

void MainScreenTempMeterPart::onCloseStart() {
    mPrevTemperature = 0.0f;
    mPrevHeatResist = 0.0f;
    mPrevColdResist = 0.0f;
    mPrevPlayerState = 0;
    mPrevHotColdIndicator = 2;
    mPrevGaugeState = 0;
    mGaugeAnimActive = false;
}

void MainScreenTempMeterPart::setTemperature(f32 temperature, s32 state) {
    mTemperature = temperature;
    mGaugeState = state;
    mDirtyFlags |= 0x1;
}

void MainScreenTempMeterPart::setHeatColdResist(f32 heat_resist, f32 cold_resist) {
    mHeatResist = heat_resist;
    mColdResist = cold_resist;
    mDirtyFlags |= 0x2;
}

// NON_MATCHING: codegen only: the floor expansion and register allocation differ; the resulting
// resistance values are identical.
void MainScreenTempMeterPart::setHeatColdResistFromLevels(s32 heat_level, s32 cold_level) {
    mHeatResist = static_cast<f32>(
        sead::Mathi::clamp(sead::Mathf::floor(getResistHotVal(heat_level)), -40, 80));
    mDirtyFlags |= 0x2;
    mColdResist = static_cast<f32>(
        sead::Mathi::clamp(sead::Mathf::floor(getResistColdVal(cold_level)), -40, 80));
}

}  // namespace uking::ui
