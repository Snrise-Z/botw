#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/MixParameter.h>
#include <nn/atk/detail/atk_BasicSound.h>

namespace nn {
namespace atk {
namespace detail {

/// A streamed sound instance.
class StreamSound : public BasicSound {
public:
    s32 GetPlaySamplePosition(bool flag) const;
    bool IsSuspendByLoadingDelay() const;
    void SetTrackChannelMixParameter(u32 track_index, u32 channel_index,
                                     const MixParameter& parameter);
};

}  // namespace detail
}  // namespace atk
}  // namespace nn
