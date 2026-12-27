#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Scalar camera curve. The endpoint weights are one; only the two inner weights are adjustable.
class RationalCubicBezier {
public:
    RationalCubicBezier();
    virtual ~RationalCubicBezier() = default;

    void setControlPointsAndWeights(f32 start, f32 control1, f32 control2, f32 end, f32 weight1,
                                    f32 weight2);
    virtual f32 evaluate(f32 t) const;

private:
    f32 mStart = 0.0f;
    f32 mControl1 = 0.0f;
    f32 mControl2 = 0.0f;
    f32 mEnd = 0.0f;
    f32 mWeight1 = 0.0f;
    f32 mWeight2 = 0.0f;
};
KSYS_CHECK_SIZE_NX150(RationalCubicBezier, 0x20);

}  // namespace uking::act
