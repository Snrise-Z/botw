#pragma once

#include <basis/seadTypes.h>

namespace ksys::snd {

enum class BgmCtrlType {
    None = 0,
    Start = 1,
    StartWithFade = 2,
    Stop = 3,
    StopWithFade = 4,
    StopWithShortFade = 5,
    Reduce = 6,
    ReduceOff = 7,
    Mute = 8,
    MuteOff = 9,
};

enum class SeCtrlType {
    None = 0,
    WorldMute = 1,
    WorldMuteOff = 2,
    EnvReduce = 3,
    EnvReduceOff = 4,
    TitleMute = 5,
};

/// Applies BGM and sound effect control requests to the sound system.
// FIXME: incomplete
class SceneSoundCtrl {
public:
    void setBgmSeCtrl(BgmCtrlType bgmCtrlType, SeCtrlType seCtrlType);
};

}  // namespace ksys::snd
