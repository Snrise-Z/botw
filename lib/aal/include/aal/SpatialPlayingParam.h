#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace aal {

class SpatialCalcResult;
class SpatialPlayingParamPool;

/// Aggregated spatial result of a playing sound source. Each listener has its own slot
/// holding the values the sound is played back with.
class SpatialPlayingParam {
public:
    SpatialPlayingParam();
    virtual ~SpatialPlayingParam();

    void reset();
    void finalize();
    void initialize(sead::Heap* heap);
    void activate();

    void aggregate(s32 listenerIndex, const SpatialCalcResult& result);

    s32 getListenerIndex(s32 index) const;
    f32 getVolume(s32 index) const;
    f32 getDist2D(s32 index, s32 side) const;
    s32 getAngleIdx(s32 index, s32 side) const;
    f32 getSpread(s32 index) const;

private:
    friend class SoundSource;
    friend class SpatialPlayingParamPool;

    /// Playback values computed for one listener.
    struct ListenerParam {
        s32 listenerIndex;  // 0x00
        f32 volume;         // 0x04
        f32 dist2D[2];      // 0x08
        s32 angleIdx[2];    // 0x10
        f32 spread;         // 0x18
    };

    /// Bounds-clamped slot access: indices outside the listener range fall back to the first
    /// slot, mirroring the behaviour of the array wrapper used by the original code.
    ListenerParam* getListenerParam(s32 index) const {
        return static_cast<u32>(index) < static_cast<u32>(mCapacity) ? mArray + index : mArray;
    }

    void clear();

    bool mActive;            // 0x08
    f32 mMinLowPassFilter;   // 0x0c
    f32 mMaxPitch;           // 0x10
    f32 mMinHighPassFilter;  // 0x14
    f32 mMaxGain;            // 0x18
    s32 mNum;                // 0x1c
    s32 mCapacity;           // 0x20
    ListenerParam* mArray;   // 0x28
};

static_assert(sizeof(SpatialPlayingParam) == 0x30, "aal::SpatialPlayingParam size mismatch");

}  // namespace aal
