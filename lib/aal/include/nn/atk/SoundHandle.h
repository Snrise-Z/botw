#pragma once

namespace nn {
namespace atk {

namespace detail {
class BasicSound;
}  // namespace detail

/// Handle that owns a single sound instance owned by the sound archive player.
class SoundHandle {
public:
    void DetachSound();
    void detail_AttachSound(detail::BasicSound* sound);

    detail::BasicSound* mSound;  // 0x0
};

}  // namespace atk
}  // namespace nn
