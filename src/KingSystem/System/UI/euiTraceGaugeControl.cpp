#include "KingSystem/System/UI/euiTraceGaugeControl.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_LayoutNameView.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace eui {

namespace {

/// Reads the float stored in the named user data of the layout's pane, falling back to the
/// control source. Leaves the value untouched when the data is missing or empty.
void readExtUserDataValue(f32* value, LayoutEx* layout, const nn::ui2d::ControlSrc& src,
                          const char* name) {
    const nn::ui2d::ResExtUserData* data = layout->GetPane()->FindExtUserDataByName(name);
    if (data == nullptr)
        data = src.FindExtUserDataByName(name);
    if (data == nullptr || data->dataLength == 0)
        return;

    *value = *reinterpret_cast<const f32*>(data->getData());
}

}  // namespace

const char* TraceGaugeControl::getClassName() const {
    return "TraceGaugeControl";
}

TraceGaugeControl::TraceGaugeControl()
    : mAnimatorGauge(nullptr), mAnimatorTrace(nullptr), mAnimatorTraceColor(nullptr),
      mAnimatorShortage(nullptr), mGaugeValue(100.0f), mPrevGaugeValue(100.0f),
      mTracingValue(100.0f), mTracingSpeed(2.0f), mTracingFraction(0.0f), mLowGaugeThreshold(20.0f),
      mEmptyGaugeThreshold(0.0f), mTracingWaitTimer(0.0f), mTracingWait(0.0f),
      mTracingEnabled(true) {}

TraceGaugeControl::TraceGaugeControl(const TraceGaugeControl& other, LayoutEx* layout,
                                     sead::Heap* heap)
    : mAnimatorGauge(nullptr), mAnimatorTrace(nullptr), mAnimatorTraceColor(nullptr),
      mAnimatorShortage(nullptr), mGaugeValue(100.0f), mPrevGaugeValue(100.0f),
      mTracingValue(100.0f), mTracingSpeed(other.mTracingSpeed),
      mTracingFraction(other.mTracingFraction), mLowGaugeThreshold(20.0f),
      mEmptyGaugeThreshold(0.0f), mTracingWaitTimer(0.0f), mTracingWait(other.mTracingWait),
      mTracingEnabled(true) {
    mLayout = layout;
    mName = other.mName;

    mAnimatorGauge = layout->createAnimatorAuto(other.mAnimatorGauge->mTagName, true);
    mAnimatorTrace = layout->createAnimatorAuto(other.mAnimatorTrace->mTagName, true);
    mAnimatorGauge->mFlags &= ~Animator::Flag_SoundLink;
    mAnimatorTrace->mFlags &= ~Animator::Flag_SoundLink;

    if (other.mAnimatorTraceColor != nullptr) {
        mAnimatorTraceColor = layout->createAnimatorAuto(other.mAnimatorTraceColor->mTagName, true);
        mAnimatorTraceColor->mFlags &= ~Animator::Flag_SoundLink;
    }

    if (other.mAnimatorShortage != nullptr) {
        mAnimatorShortage = layout->createAnimatorAuto(other.mAnimatorShortage->mTagName, true);
        mAnimatorShortage->mFlags &= ~Animator::Flag_SoundLink;
    }
}

TraceGaugeControl::~TraceGaugeControl() = default;

void TraceGaugeControl::initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    mLayout = layout;

    const nn::ui2d::Pane* pane = layout->GetPane();
    if (pane->GetParent() != nullptr)
        mName = pane->GetName();
    else
        mName = reinterpret_cast<const nn::ui2d::LayoutNameView*>(layout)->mName;

    mAnimatorGauge = layout->createAnimatorAuto(src.FindFunctionalAnimName("GaugeRatio"), true);
    mAnimatorTrace = layout->createAnimatorAuto(src.FindFunctionalAnimName("TraceRatio"), true);
    mAnimatorGauge->mFlags &= ~Animator::Flag_SoundLink;
    mAnimatorTrace->mFlags &= ~Animator::Flag_SoundLink;

    const char* trace_color_anim = src.FindFunctionalAnimName("TraceColor");
    if (trace_color_anim != nullptr && trace_color_anim[0] != '\0') {
        mAnimatorTraceColor = layout->tryCreateAnimatorAutoWithWarning(trace_color_anim, true);
        if (mAnimatorTraceColor != nullptr)
            mAnimatorTraceColor->mFlags &= ~Animator::Flag_SoundLink;
    }

    const char* shortage_anim = src.FindFunctionalAnimName("Shortage");
    if (shortage_anim != nullptr && shortage_anim[0] != '\0') {
        mAnimatorShortage = layout->tryCreateAnimatorAutoWithWarning(shortage_anim, true);
        if (mAnimatorShortage != nullptr)
            mAnimatorShortage->mFlags &= ~Animator::Flag_SoundLink;
    }

    readExtUserDataValue(&mTracingSpeed, layout, src, "TracingSpeed");
    readExtUserDataValue(&mTracingFraction, layout, src, "TracingFraction");
    readExtUserDataValue(&mTracingWait, layout, src, "TracingWait");
}

// NON_MATCHING: only register allocation differs: the gauge value and the previous gauge value are
// held in the opposite floating-point registers, so the gauge value reloaded after the shortage
// animation update reaches the tracing comparison through a different register; the operations,
// calls and branches are identical.
void TraceGaugeControl::Update(f32 dt) {
    const f32 gauge = mGaugeValue;
    const f32 prev_gauge = mPrevGaugeValue;

    bool changed;
    if (gauge != prev_gauge) {
        if (mAnimatorShortage != nullptr) {
            f32 frame = 0.0f;
            if (gauge <= mEmptyGaugeThreshold)
                frame = 2.0f;
            else if (gauge <= mLowGaugeThreshold)
                frame = 1.0f;

            if (mAnimatorShortage->mFrame != frame)
                mAnimatorShortage->Stop(frame);
        }

        if (mTracingValue == mPrevGaugeValue)
            mTracingWaitTimer = mTracingWait;

        mPrevGaugeValue = mGaugeValue;

        if (gauge < prev_gauge) {
            applyAnimation_();
            return;
        }
        if (mGaugeValue == mTracingValue) {
            applyAnimation_();
            return;
        }

        changed = true;
    } else {
        if (mPrevGaugeValue == mTracingValue)
            return;

        changed = false;
    }

    if (!mTracingEnabled) {
        if (changed)
            applyAnimation_();
        return;
    }

    if (mTracingWaitTimer > 0.0f) {
        sead::Mathf::chase(&mTracingWaitTimer, 0.0f, dt);
        if (changed)
            applyAnimation_();
        return;
    }

    const f32 step = sead::Mathf::max(mTracingSpeed,
                                      sead::Mathf::abs(mTracingValue - gauge) * mTracingFraction) *
                     dt;
    sead::Mathf::chase(&mTracingValue, gauge, step);
    applyAnimation_();
}

void TraceGaugeControl::applyAnimation_() {
    const f32 gauge_ratio = mPrevGaugeValue;
    const f32 trace_ratio = mTracingValue;
    const f32 gauge_inv = 1.0f - gauge_ratio / 100.0f;
    const f32 trace_inv = 1.0f - trace_ratio / 100.0f;

    if (gauge_ratio > trace_ratio) {
        mAnimatorGauge->Stop(gauge_inv * static_cast<f32>(mAnimatorGauge->GetFrameSize()));
        mAnimatorTrace->Stop(trace_inv * static_cast<f32>(mAnimatorTrace->GetFrameSize()));
        if (mAnimatorTraceColor != nullptr)
            mAnimatorTraceColor->Stop(1.0f);
    } else if (gauge_ratio < trace_ratio) {
        mAnimatorGauge->Stop(trace_inv * static_cast<f32>(mAnimatorGauge->GetFrameSize()));
        mAnimatorTrace->Stop(gauge_inv * static_cast<f32>(mAnimatorTrace->GetFrameSize()));
        if (mAnimatorTraceColor != nullptr)
            mAnimatorTraceColor->Stop(0.0f);
    } else {
        mAnimatorGauge->Stop(gauge_inv * static_cast<f32>(mAnimatorGauge->GetFrameSize()));
        mAnimatorTrace->Stop(0.0f);
        if (mAnimatorTraceColor != nullptr)
            mAnimatorTraceColor->Stop(1.0f);
    }
}

void TraceGaugeControl::setGaugeValue(f32 value) {
    if (value >= 0.0f && value <= 100.0f)
        mGaugeValue = value;
}

void TraceGaugeControl::setTracingSpeed(f32 speed) {
    if (speed >= 0.0f && speed <= 100.0f)
        mTracingSpeed = speed;
}

void TraceGaugeControl::setTracingFraction(f32 fraction) {
    if (fraction >= 0.0f && fraction <= 1.0f)
        mTracingFraction = fraction;
}

void TraceGaugeControl::setTracingValue(f32 value) {
    mTracingValue = value;
    applyAnimation_();
}

}  // namespace eui
