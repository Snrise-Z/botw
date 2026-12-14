#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Computes the gain and the inverted parameters of a roll-off curve for one attenuation model.
class IRollOffCurveStrategy {
public:
    virtual ~IRollOffCurveStrategy();

    virtual f32 calc(f32 distance, f32 refDistance, f32 maxDistance, f32 rollOffFactor,
                     f32 preCalcFactor) const = 0;
    virtual f32 calcPreCalcFactor(f32 refDistance, f32 maxDistance, f32 rollOffFactor) const = 0;
    virtual f32 calcRolloff(f32 distance, f32 gain, f32 refDistance, f32 maxDistance) const = 0;
    virtual f32 calcRefDistance(f32 distance, f32 gain, f32 rollOffFactor,
                                f32 maxDistance) const = 0;
    virtual f32 calcDistance(f32 gain, f32 refDistance, f32 rollOffFactor,
                             f32 maxDistance) const = 0;
};

/// Inverse distance roll-off model.
class RollOffCurveStrategyInv : public IRollOffCurveStrategy {
public:
    ~RollOffCurveStrategyInv() override;

    f32 calc(f32 distance, f32 refDistance, f32 maxDistance, f32 rollOffFactor,
             f32 preCalcFactor) const override;
    f32 calcPreCalcFactor(f32 refDistance, f32 maxDistance, f32 rollOffFactor) const override;
    f32 calcRolloff(f32 distance, f32 gain, f32 refDistance, f32 maxDistance) const override;
    f32 calcRefDistance(f32 distance, f32 gain, f32 rollOffFactor, f32 maxDistance) const override;
    f32 calcDistance(f32 gain, f32 refDistance, f32 rollOffFactor, f32 maxDistance) const override;
};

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

/// Exponential distance roll-off model.
class RollOffCurveStrategyExp : public IRollOffCurveStrategy {
public:
    ~RollOffCurveStrategyExp() override;

    f32 calc(f32 distance, f32 refDistance, f32 maxDistance, f32 rollOffFactor,
             f32 preCalcFactor) const override;
    f32 calcPreCalcFactor(f32 refDistance, f32 maxDistance, f32 rollOffFactor) const override;
    f32 calcRolloff(f32 distance, f32 gain, f32 refDistance, f32 maxDistance) const override;
    f32 calcRefDistance(f32 distance, f32 gain, f32 rollOffFactor, f32 maxDistance) const override;
    f32 calcDistance(f32 gain, f32 refDistance, f32 rollOffFactor, f32 maxDistance) const override;
};

}  // namespace aal
