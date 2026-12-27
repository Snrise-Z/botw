#pragma once

#include <basis/seadTypes.h>
#include <math/seadVectorFwd.h>

// Declarations for sead vector helpers that the game uses but that are missing from the pinned sead
// submodule. Keep them here until sead gains them upstream.

namespace sead {

/// Rotates @a vec around the Y axis by @a angle radians, in place.
void rotateY(Vector3<f32>* vec, f32 angle);

/// Rotates @a vec around the Z axis by @a angle radians, in place.
void rotateZ(Vector3<f32>* vec, f32 angle);

}  // namespace sead
