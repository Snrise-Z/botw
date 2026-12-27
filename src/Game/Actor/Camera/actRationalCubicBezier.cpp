#include "Game/Actor/Camera/actRationalCubicBezier.h"
#include <math/seadMathCalcCommon.h>

namespace uking::act {

s32 factorial(s32 n);

RationalCubicBezier::RationalCubicBezier() = default;

void RationalCubicBezier::setControlPointsAndWeights(f32 start, f32 control1, f32 control2, f32 end,
                                                     f32 weight1, f32 weight2) {
    mStart = start;
    mControl1 = control1;
    mControl2 = control2;
    mEnd = end;
    mWeight1 = sead::Mathf::clampMin(weight1, 0.0f);
    mWeight2 = sead::Mathf::clampMin(weight2, 0.0f);
}

// NON_MATCHING: The clamp branches on the lower bound and the independent squared terms are
// scheduled differently. The weighted sums keep the same order.
f32 RationalCubicBezier::evaluate(f32 t) const {
    t = sead::Mathf::clamp(t, 0.0f, 1.0f);
    const s32 degree_factorial = factorial(3);
    const f32 u = 1.0f - t;

    // The Bernstein coefficients divide by i! (3-i)! after multiplying the powers.
    const auto endpoint = [degree_factorial](f32 x) {
        if (degree_factorial == 0)
            return 1.0f;
        return degree_factorial * sead::Mathf::pow(x, 3.0f) / degree_factorial;
    };
    const f32 b0 = endpoint(u);
    const f32 b1 = degree_factorial * t * (u * u) / 2.0f;
    const f32 b2 = degree_factorial * (t * t) * u / 2.0f;
    const f32 b3 = endpoint(t);

    const f32 w1 = b1 * mWeight1;
    const f32 w2 = b2 * mWeight2;
    const f32 weight = b0 + w1 + w2 + b3;
    if (weight == 0.0f)
        return mStart;
    return (b0 * mStart + w1 * mControl1 + w2 * mControl2 + b3 * mEnd) / weight;
}

}  // namespace uking::act
