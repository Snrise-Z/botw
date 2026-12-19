#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Per-listener outcome of a spatial calculation. Only the fields read or written by
/// decompiled code are named; the rest (positioning matrices, distance, rates) is still
/// unmodelled.
struct SpatialCalcResult {
    bool mIsValid;       // 0x00
    f32 volume;          // 0x04
    f32 lowPassFilter;   // 0x08
    f32 pitch;           // 0x0c
    f32 highPassFilter;  // 0x10
    f32 spread;          // 0x14
    f32 gain;            // 0x18
    f32 dist2D[2];       // 0x1c
    s32 angleIdx[2];     // 0x24
    u8 _2c[0x60];        // 0x2c
    f32 distance3D;      // 0x8c
    u8 _90[0x8];         // 0x90
};

static_assert(sizeof(SpatialCalcResult) == 0x98, "aal::SpatialCalcResult size mismatch");

}  // namespace aal
