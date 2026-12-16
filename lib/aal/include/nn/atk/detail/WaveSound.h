#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/detail/atk_BasicSound.h>

namespace nn {
namespace atk {
namespace detail {

/// A wave (fully resident) sound instance.
class WaveSound : public BasicSound {
public:
    void SetChannelPriority(s32 priority);
    s32 GetPlaySamplePosition(bool flag) const;
};

}  // namespace detail
}  // namespace atk
}  // namespace nn
