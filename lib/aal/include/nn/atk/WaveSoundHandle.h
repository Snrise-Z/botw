#pragma once

namespace nn {
namespace atk {

class SoundHandle;

namespace detail {
class WaveSound;
}  // namespace detail

/// Special handle that gives access to the wave sound behind a sound handle.
class WaveSoundHandle {
public:
    WaveSoundHandle(SoundHandle* handle);
    void DetachSound();

    detail::WaveSound* mSound;  // 0x0
};

}  // namespace atk
}  // namespace nn
