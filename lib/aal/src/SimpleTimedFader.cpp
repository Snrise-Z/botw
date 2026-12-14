#include "aal/SimpleTimedFader.h"

#include <math/seadMathCalcCommon.h>

#include "aal/Settings.h"
#include "aal/SystemAccessor.h"

namespace aal {

SimpleTimedFader::SimpleTimedFader(f32 value) : mTargetValue(value) {
    mValue = value;
    mNextValue = value;
    mRate = 0.0f;
}

void SimpleTimedFader::setValueImmediate(f32 value) {
    mTargetValue = value;
    mValue = value;
    mNextValue = value;
    mRate = 0.0f;
}

// NON_MATCHING: the product and the current value are assigned to the opposite floating-point
// registers; the values stored are identical.
void SimpleTimedFader::calc() {
    if (mValue == mTargetValue)
        return;

    mValue = mNextValue;
    Settings* settings = SystemAccessor::getSettings();
    f32 value = mValue + settings->mFrameWaitIntervalStepRate * mRate;
    if (mRate >= 0.0f) {
        if (value > mTargetValue)
            value = mTargetValue;
    } else {
        if (value < mTargetValue)
            value = mTargetValue;
    }
    mNextValue = value;
}

// NON_MATCHING: the product and the current value are assigned to the opposite floating-point
// registers; the values stored are identical.
void SimpleTimedFader::moveTo(f32 target, f32 fade_time) {
    // Also returns for a NaN fade time, matching the original.
    if (!(fade_time >= 0.0f))
        return;

    mTargetValue = target;
    if (fade_time != 0.0f && mValue != target) {
        mRate = (target - mValue) / fade_time;
        Settings* settings = SystemAccessor::getSettings();
        f32 value = mValue + settings->mFrameWaitIntervalStepRate * mRate;
        if (mRate >= 0.0f) {
            if (value > mTargetValue)
                value = mTargetValue;
        } else {
            if (value < mTargetValue)
                value = mTargetValue;
        }
        mNextValue = value;
    } else {
        setValueImmediate(target);
    }
}

// NON_MATCHING: the product and the current value are assigned to the opposite floating-point
// registers; the values stored are identical.
void SimpleTimedFader::moveToTargetByStep(f32 target, f32 step) {
    // Also returns for a NaN step, matching the original.
    if (!(step >= 0.0f))
        return;

    mTargetValue = target;
    if (step != 0.0f && mValue != target) {
        mRate = target - mValue > 0.0f ? step : -step;
        Settings* settings = SystemAccessor::getSettings();
        f32 value = mValue + settings->mFrameWaitIntervalStepRate * mRate;
        if (mRate >= 0.0f) {
            if (value > mTargetValue)
                value = mTargetValue;
        } else {
            if (value < mTargetValue)
                value = mTargetValue;
        }
        mNextValue = value;
    } else {
        setValueImmediate(target);
    }
}

f32 SimpleTimedFader::toCurvedValue(FadeCurveType curve_type, f32 value) {
    switch (curve_type) {
    case FadeCurveType::Square:
        return value * value;
    case FadeCurveType::Sqrt:
        return sead::Mathf::sqrt(value);
    case FadeCurveType::Sin:
        return sead::Mathf::sin(value * sead::Mathf::piHalf());
    default:
        return value;
    }
}

}  // namespace aal
