#pragma once

namespace ksys::snd {

/// The priority list owns the transition settings and deletes them through their primary interface.
class MusicTransitionSetting {
public:
    virtual ~MusicTransitionSetting();
};

}  // namespace ksys::snd
