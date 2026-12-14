#include "aal/BiquadFilterPreset.h"

#include <math/seadMathCalcCommon.h>

namespace aal {

BiquadFilterPreset::BiquadFilterCallback::~BiquadFilterCallback() {}

void BiquadFilterPreset::BiquadFilterCallback::GetCoefficients(
    nn::atk::BiquadFilterCoefficients* coefficients, s32 index, f32 param) const {
    getCofficientsImpl_(coefficients, index, param);
}

void BiquadFilterPreset::BiquadFilterCallback::getCofficientsImpl_(
    nn::atk::BiquadFilterCoefficients* coefficients, s32 index, f32 param) const {
    s32 i = static_cast<s32>(param * (mCoefficientNum - 1));
    s32 clamped = sead::Mathi::clampMax(i, mCoefficientNum - 1);
    if (i < 0)
        clamped = 0;
    *coefficients = mCoefficients[clamped];
}

BiquadFilterPreset::BiquadFilterCallbackWithWeight::~BiquadFilterCallbackWithWeight() {}

void BiquadFilterPreset::BiquadFilterCallbackWithWeight::getCofficientsImpl_(
    nn::atk::BiquadFilterCoefficients* coefficients, s32 index, f32 param) const {
    f32 weight = param * (2.0f - param);
    s32 i = static_cast<s32>(weight * (mCoefficientNum - 1));
    s32 clamped = sead::Mathi::clampMax(i, mCoefficientNum - 1);
    if (i < 0)
        clamped = 0;
    *coefficients = mCoefficients[clamped];
}

}  // namespace aal
