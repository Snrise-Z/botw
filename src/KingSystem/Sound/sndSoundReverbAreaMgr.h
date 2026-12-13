#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::snd {

class SoundReverbArea;

/// Manages the registered sound reverb areas of the sound system.
class SoundReverbAreaMgr {
public:
    SoundReverbAreaMgr();
    virtual ~SoundReverbAreaMgr();

    void init(sead::Heap* heap);

    void addArea(SoundReverbArea* area);
    void removeArea(SoundReverbArea* area);

private:
    u8 _08[0x90];  // 0x08
};
KSYS_CHECK_SIZE_NX150(SoundReverbAreaMgr, 0x98);

}  // namespace ksys::snd
