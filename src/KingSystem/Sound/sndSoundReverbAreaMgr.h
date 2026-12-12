#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::snd {

/// Manages the sound software reverb areas: keeps a list of the registered areas and applies
/// their settings to the reverb FX. The implementation is not decompiled yet.
class SoundReverbAreaMgr {
public:
    SoundReverbAreaMgr();
    virtual ~SoundReverbAreaMgr();

    void init(sead::Heap* heap);

private:
    u8 _08[0x90];  // 0x08
};
KSYS_CHECK_SIZE_NX150(SoundReverbAreaMgr, 0x98);

}  // namespace ksys::snd
