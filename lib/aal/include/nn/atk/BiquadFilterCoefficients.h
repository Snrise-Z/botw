#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

/// Coefficients of a biquad filter. The values are signed fixed point numbers.
struct BiquadFilterCoefficients {
    s16 b0;  // 0x0
    s16 b1;  // 0x2
    s16 b2;  // 0x4
    s16 a1;  // 0x6
    s16 a2;  // 0x8
};
static_assert(sizeof(BiquadFilterCoefficients) == 0xA, "nn::atk::BiquadFilterCoefficients size");

}  // namespace atk
}  // namespace nn
