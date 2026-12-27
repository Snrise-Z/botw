#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>

namespace aal {

/// Per-listener outcome of a spatial calculation. Mono sources use the same pan on both sides.
struct SpatialCalcResult {
    SpatialCalcResult() { reset(); }

    void reset() {
        mIsValid = false;
        volume = 1.0f;
        lowPassFilter = 0.0f;
        pitch = 1.0f;
        highPassFilter = 0.0f;
        spread = 0.0f;
        gain = 1.0f;
        worldMatrix = sead::Matrix34f::zero;
        localMatrix = sead::Matrix34f::zero;
        distance3D = 0.0f;
        listenerDirectivityRate = 1.0f;
        coneRate = 0.0f;
        for (s32 side = 0; side < 2; ++side) {
            dist2D[side] = 0.0f;
            angleIdx[side] = 0;
        }
    }

    /// Culling leaves the listener active, with no contribution to the mix.
    void mute() {
        volume = 0.0f;
        lowPassFilter = 0.0f;
        highPassFilter = 0.0f;
        spread = 0.0f;
        gain = 0.0f;
    }

    bool mIsValid;                // 0x00
    f32 volume;                   // 0x04
    f32 lowPassFilter;            // 0x08
    f32 pitch;                    // 0x0c
    f32 highPassFilter;           // 0x10
    f32 spread;                   // 0x14
    f32 gain;                     // 0x18
    f32 dist2D[2];                // 0x1c
    s32 angleIdx[2];              // 0x24
    sead::Matrix34f worldMatrix;  // 0x2c
    sead::Matrix34f localMatrix;  // 0x5c
    f32 distance3D;               // 0x8c
    f32 listenerDirectivityRate;  // 0x90
    f32 coneRate;                 // 0x94
};

static_assert(sizeof(SpatialCalcResult) == 0x98, "aal::SpatialCalcResult size mismatch");

}  // namespace aal
