#pragma once

#include "aal/IRollOffCurveStrategy.h"

namespace aal {

/// Linear distance roll-off model.
class RollOffCurveStrategyLinear : public IRollOffCurveStrategy {
public:
    ~RollOffCurveStrategyLinear() override;

    f32 calc(f32 distance, f32 refDistance, f32 maxDistance, f32 rollOffFactor,
             f32 preCalcFactor) const override;
    f32 calcPreCalcFactor(f32 refDistance, f32 maxDistance, f32 rollOffFactor) const override;
    f32 calcRolloff(f32 distance, f32 gain, f32 refDistance, f32 maxDistance) const override;
    f32 calcRefDistance(f32 distance, f32 gain, f32 rollOffFactor, f32 maxDistance) const override;
    f32 calcDistance(f32 gain, f32 refDistance, f32 rollOffFactor, f32 maxDistance) const override;
};

}  // namespace aal
