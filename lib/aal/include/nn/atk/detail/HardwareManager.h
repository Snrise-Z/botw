#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/BiquadFilterCallback.h>

namespace nn {
namespace atk {
namespace detail {
namespace driver {

/// Owns the audio hardware renderer and the biquad filter callbacks registered with it.
class HardwareManager {
public:
    /// Registers or clears the callback used to compute the coefficients of the filter with the
    /// given hardware register index.
    void SetBiquadFilterCallback(s32 index, const nn::atk::BiquadFilterCallback* callback);
};

}  // namespace driver
}  // namespace detail
}  // namespace atk
}  // namespace nn
