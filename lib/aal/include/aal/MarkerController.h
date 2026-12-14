#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class SoundSource;

/// Tracks the playback position of a sound source and fires the registered marker callbacks.
/// Only the members used by decompiled code are modelled.
class MarkerController {
public:
    MarkerController();

    void setup(SoundSource* soundSource);
    void reset();
    void calcMarker(s32 startSamplePos, s32 loopCount);

private:
    SoundSource* mSoundSource;  // 0x00
    u8 _08[0x10];               // 0x08
    s32 _18;                    // 0x18
    u8 _1c[0x4];                // 0x1c
    void* _20;                  // 0x20
    s32 mPrevSamplePos;         // 0x28
    s32 mPrevLoopCount;         // 0x2c
};
KSYS_CHECK_SIZE_NX150(MarkerController, 0x30);

}  // namespace aal
