#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

/// Per-channel gains applied to an output channel group, one value per speaker.
struct MixParameter {
    f32 mVolume[6];  // 0x0
};

}  // namespace atk
}  // namespace nn
