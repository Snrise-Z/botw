#include "aal/RollOffCurveStrategyExp.h"
#include "aal/RollOffCurveStrategyInv.h"
#include "aal/RollOffCurveStrategyLinear.h"

#include <math/seadMathCalcCommon.h>

namespace aal {

namespace {

// Smallest value the attenuation routines treat as non-zero.
const f32 cMinValue = 3.0518509447574615e-05f;
// Values between this bound and cMinValue are flushed to zero.
const f32 cNegMinValue = -3.0517578125e-05f;

// Equivalent to sead::Mathf::min, written so the comparison matches the original.
f32 minValue(f32 a, f32 b) {
    return a >= b ? b : a;
}

// Flushes tiny values to zero to keep gains from lingering at near-zero magnitudes.
f32 flushTinyToZero(f32 value) {
    if (value > cNegMinValue && value < cMinValue)
        value = 0.0f;
    return value;
}

// exp(log(base) * exponent), with the zero and infinity cases of pow handled explicitly. The
// negated comparisons treat both signed zero bounds as the single zero case.
f32 calcPow(f32 base, f32 exponent) {
    if (base == 0.0f) {
        if (!(exponent > 0.0f)) {
            if (!(exponent < 0.0f))
                return 1.0f;
            return sead::Mathf::infinity();
        }
        return 0.0f;
    }

    return sead::Mathf::expTable(sead::Mathf::logTable(base) * exponent);
}

}  // namespace

IRollOffCurveStrategy::~IRollOffCurveStrategy() {}

RollOffCurveStrategyInv::~RollOffCurveStrategyInv() {}

f32 RollOffCurveStrategyInv::calc(f32 distance, f32 refDistance, f32 maxDistance, f32 rollOffFactor,
                                  f32 preCalcFactor) const {
    if (distance <= refDistance)
        return 1.0f;

    distance = minValue(distance, maxDistance);
    return flushTinyToZero(refDistance / (distance * rollOffFactor + preCalcFactor));
}

f32 RollOffCurveStrategyInv::calcPreCalcFactor(f32 refDistance, f32 maxDistance,
                                               f32 rollOffFactor) const {
    return (1.0f - rollOffFactor) * refDistance;
}

f32 RollOffCurveStrategyInv::calcRolloff(f32 distance, f32 gain, f32 refDistance,
                                         f32 maxDistance) const {
    if (refDistance <= 0.0f || distance <= refDistance)
        return -1.0f;

    const f32 g = sead::Mathf::clampMin(gain, cMinValue);
    return (1.0f - g) * refDistance / (g * (distance - refDistance));
}

f32 RollOffCurveStrategyInv::calcRefDistance(f32 distance, f32 gain, f32 rollOffFactor, f32) const {
    if (distance <= 0.0f || rollOffFactor <= 0.0f)
        return -1.0f;

    const f32 g = sead::Mathf::clampMin(gain, cMinValue);
    const f32 divisor = 1.0f - g * (1.0f - rollOffFactor);
    if (divisor <= 0.0f)
        return -1.0f;

    const f32 refDistance = g * rollOffFactor * distance / divisor;
    if (refDistance <= 0.0f)
        return -1.0f;
    return refDistance;
}

f32 RollOffCurveStrategyInv::calcDistance(f32 gain, f32 refDistance, f32 rollOffFactor, f32) const {
    if (refDistance <= 0.0f || rollOffFactor <= 0.0f)
        return -1.0f;

    const f32 denominator = gain * rollOffFactor;
    if (denominator <= 0.0f)
        return -1.0f;

    const f32 g = sead::Mathf::clampMin(gain, cMinValue);
    return (1.0f - g) * refDistance / denominator + refDistance;
}

RollOffCurveStrategyLinear::~RollOffCurveStrategyLinear() {}

f32 RollOffCurveStrategyLinear::calc(f32 distance, f32 refDistance, f32 maxDistance,
                                     f32 rollOffFactor, f32 preCalcFactor) const {
    if (distance <= refDistance)
        return 1.0f;

    distance = minValue(distance, maxDistance);
    return flushTinyToZero(1.0f - (distance - refDistance) * preCalcFactor);
}

f32 RollOffCurveStrategyLinear::calcPreCalcFactor(f32 refDistance, f32 maxDistance,
                                                  f32 rollOffFactor) const {
    return rollOffFactor / (maxDistance - refDistance);
}

f32 RollOffCurveStrategyLinear::calcRolloff(f32 distance, f32 gain, f32 refDistance,
                                            f32 maxDistance) const {
    if (distance <= refDistance || refDistance >= maxDistance)
        return -1.0f;

    return (1.0f - gain) * (maxDistance - refDistance) / (distance - refDistance);
}

f32 RollOffCurveStrategyLinear::calcRefDistance(f32 distance, f32 gain, f32 rollOffFactor,
                                                f32 maxDistance) const {
    if (distance <= 0.0f || rollOffFactor <= 0.0f || maxDistance <= 0.0f)
        return -1.0f;

    const f32 g = sead::Mathf::clampMin(gain, cMinValue);
    const f32 divisor = g + rollOffFactor - 1.0f;
    if (divisor == 0.0f)
        return -1.0f;

    return (distance * rollOffFactor - (1.0f - g) * maxDistance) / divisor;
}

f32 RollOffCurveStrategyLinear::calcDistance(f32 gain, f32 refDistance, f32 rollOffFactor,
                                             f32 maxDistance) const {
    if (refDistance <= 0.0f || rollOffFactor <= 0.0f || maxDistance <= 0.0f)
        return -1.0f;

    const f32 g = sead::Mathf::clampMin(gain, cMinValue);
    return (1.0f - g) * (maxDistance - refDistance) / rollOffFactor + refDistance;
}

RollOffCurveStrategyExp::~RollOffCurveStrategyExp() {}

f32 RollOffCurveStrategyExp::calc(f32 distance, f32 refDistance, f32 maxDistance, f32 rollOffFactor,
                                  f32 preCalcFactor) const {
    if (distance <= refDistance)
        return 1.0f;

    distance = minValue(distance, maxDistance);
    return flushTinyToZero(calcPow(distance, -rollOffFactor) * preCalcFactor);
}

f32 RollOffCurveStrategyExp::calcPreCalcFactor(f32 refDistance, f32 maxDistance,
                                               f32 rollOffFactor) const {
    return calcPow(1.0f / refDistance, -rollOffFactor);
}

f32 RollOffCurveStrategyExp::calcRolloff(f32 distance, f32 gain, f32 refDistance,
                                         f32 maxDistance) const {
    if (refDistance <= 0.0f || distance <= refDistance)
        return -1.0f;

    const f32 g = sead::Mathf::clampMin(gain, cMinValue);
    return sead::Mathf::logTable(1.0f / g) / sead::Mathf::logTable(distance / refDistance);
}

f32 RollOffCurveStrategyExp::calcRefDistance(f32 distance, f32 gain, f32 rollOffFactor,
                                             f32 maxDistance) const {
    if (distance <= 0.0f || rollOffFactor <= 0.0f)
        return -1.0f;

    const f32 g = sead::Mathf::clampMin(gain, cMinValue);
    const f32 refDistance = distance / calcPow(1.0f / g, 1.0f / rollOffFactor);
    if (refDistance <= 0.0f)
        return -1.0f;
    return refDistance;
}

f32 RollOffCurveStrategyExp::calcDistance(f32 gain, f32 refDistance, f32 rollOffFactor,
                                          f32 maxDistance) const {
    if (refDistance <= 0.0f || rollOffFactor <= 0.0f)
        return -1.0f;

    const f32 g = sead::Mathf::clampMin(gain, cMinValue);
    return calcPow(1.0f / g, 1.0f / rollOffFactor) * refDistance;
}

}  // namespace aal
