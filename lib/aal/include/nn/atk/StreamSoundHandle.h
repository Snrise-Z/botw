#pragma once

namespace nn {
namespace atk {

class SoundHandle;

namespace detail {
class StreamSound;
}  // namespace detail

/// Special handle that gives access to the stream sound behind a sound handle.
class StreamSoundHandle {
public:
    StreamSoundHandle(SoundHandle* handle);
    void DetachSound();

    detail::StreamSound* mSound;  // 0x0
};

}  // namespace atk
}  // namespace nn
