#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/BiquadFilterCoefficients.h>

namespace nn {
namespace atk {

/// Interface used by the audio driver to compute biquad filter coefficients.
class BiquadFilterCallback {
public:
    virtual ~BiquadFilterCallback() = default;

    virtual void GetCoefficients(BiquadFilterCoefficients* coefficients, s32 index,
                                 f32 param) const = 0;
};

}  // namespace atk
}  // namespace nn
