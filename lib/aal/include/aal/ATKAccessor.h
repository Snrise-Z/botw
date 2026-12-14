#pragma once

namespace nn {
namespace atk {
class SoundArchivePlayer;
}
}  // namespace nn

namespace aal {

/// Provides access to the sound archive player owned by the SDK foundation.
class ATKAccessor {
public:
    static nn::atk::SoundArchivePlayer* getSoundArchivePlayer();
};

}  // namespace aal
