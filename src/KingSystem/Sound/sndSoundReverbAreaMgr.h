#pragma once

#include <basis/seadTypes.h>

namespace ksys::snd {

class SoundReverbArea;

/// Manages the registered sound reverb areas of the sound system.
class SoundReverbAreaMgr {
public:
    void addArea(SoundReverbArea* area);
    void removeArea(SoundReverbArea* area);
};

}  // namespace ksys::snd
