#include "aal/TimedFader.h"

#include <math/seadMathCalcCommon.h>

#include "aal/Settings.h"
#include "aal/System.h"

namespace aal {

inline f32 TimedFader::toLinearValue_(f32 value) const {
    if (mCurveType == FadeCurveType::Linear || mCurveScale == 0.0f)
        return value;

    const f32 sign = value >= 0.0f ? 1.0f : -1.0f;
    const f32 t = sead::Mathf::min(1.0f, sead::Mathf::abs(value) / mCurveScale);
    switch (mCurveType) {
    case FadeCurveType::Square:
        return sign * sead::Mathf::sqrt(t) * mCurveScale;
    case FadeCurveType::Sqrt:
        return sign * t * t * mCurveScale;
    case FadeCurveType::Sin:
        return sign * sead::Mathf::asin(t) / sead::Mathf::piHalf() * mCurveScale;
    default:
        return value;
    }
}

inline f32 TimedFader::toCurvedValue_(f32 value) const {
    if (mCurveType == FadeCurveType::Linear || mCurveScale == 0.0f)
        return value;

    const f32 sign = value >= 0.0f ? 1.0f : -1.0f;
    const f32 t = sead::Mathf::min(1.0f, sead::Mathf::abs(value) / mCurveScale);
    switch (mCurveType) {
    case FadeCurveType::Square:
        return sign * t * t * mCurveScale;
    case FadeCurveType::Sqrt:
        return sign * sead::Mathf::sqrt(t) * mCurveScale;
    case FadeCurveType::Sin:
        return sign * sead::Mathf::sin(t * sead::Mathf::piHalf()) * mCurveScale;
    default:
        return value;
    }
}

inline void TimedFader::calcNextValue_() {
    const f32 delta = System::instance()->getSettings()->getFrameDelta();
    f32 value = mLinearValue + delta * mRate;
    if (mRate >= 0.0f) {
        if (value > mTargetLinearValue)
            value = mTargetLinearValue;
    } else {
        if (value < mTargetLinearValue)
            value = mTargetLinearValue;
    }
    mNextLinearValue = value;
}

TimedFader::TimedFader(f32 value, FadeCurveType curve_type, f32 curve_scale)
    : mCurveType(curve_type), mCurveScale(curve_scale) {
    setValueImmediate(value);
}

void TimedFader::setValueImmediate(f32 value) {
    const f32 linear = toLinearValue_(value);
    mTargetValue = value;
    mValue = value;
    mLinearValue = linear;
    mNextLinearValue = linear;
    mTargetLinearValue = linear;
    mRate = 0.0f;
}

void TimedFader::calc() {
    if (mLinearValue == mTargetLinearValue)
        return;

    mLinearValue = mNextLinearValue;
    if (mLinearValue == mTargetLinearValue) {
        // Use the exact target rather than round-tripping it through the curve.
        mValue = mTargetValue;
        return;
    }

    mValue = toCurvedValue_(mLinearValue);
    calcNextValue_();
}

// NON_MATCHING: The compiler reuses the fade-time comparison and loads the curve type in each
// branch instead of before the split. The immediate and timed conversion blocks are reordered.
void TimedFader::moveTo(f32 target, f32 fade_time) {
    if (!(fade_time >= 0.0f))
        return;

    mTargetValue = target;
    if (fade_time != 0.0f && mValue != target) {
        mTargetLinearValue = toLinearValue_(target);
        mRate = (mTargetLinearValue - mLinearValue) / fade_time;
        calcNextValue_();
    } else {
        setValueImmediate(target);
    }
}

}  // namespace aal
