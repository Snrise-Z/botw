#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {
namespace detail {
namespace driver {

/// The audio driver thread that runs per-frame user callbacks.
class SoundThread {
public:
    static SoundThread* GetInstance();

    /// Registers a callback that is invoked once per audio frame.
    void RegisterSoundFrameUserCallback(void (*callback)(unsigned long), unsigned long arg);
    /// Removes the callback registered with RegisterSoundFrameUserCallback.
    void ClearSoundFrameUserCallback();
};

}  // namespace driver
}  // namespace detail
}  // namespace atk
}  // namespace nn
