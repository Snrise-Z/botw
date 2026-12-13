#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class Arbiter;
class SpatialCalculator;

/// A sound source. Only the members and methods used by decompiled code are modelled.
class SoundSource {
public:
    SoundSource();
    virtual ~SoundSource();

    void initialize(sead::Heap* heap);
    void finalize();
    void reset();
    void spatialCalc();
    void calc();
    void kill();
    void stop(f32 fadeOutTime, f32 rate);
    void execOnDestroyWaveAsset(u64 assetId, u64 waveId, bool unknown1, bool unknown2);
    void detachSoundGroup();
    bool isAttachedSound() const;

    SpatialCalculator* getSpatialCalculator() const { return mSpatialCalculator; }

private:
    friend class Arbiter;

    bool mInitialized;  // 0x08
    u8 _09[0x0c - 0x09];
    s32 mState;          // 0x0c
    s32 mSoundSourceId;  // 0x10
    u8 _14[0x1a0 - 0x14];
    SpatialCalculator* mSpatialCalculator;  // 0x1a0
    u8 _1a8[0x1f0 - 0x1a8];
};

KSYS_CHECK_SIZE_NX150(SoundSource, 0x1f0);

}  // namespace aal
