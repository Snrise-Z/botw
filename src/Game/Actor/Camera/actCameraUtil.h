#pragma once

#include <math/seadVector.h>

namespace uking::act {

/// Scales @a pos (a position in the [-1, 1] screen space) by the half size of the viewport and
/// writes the result to @a out.
void scaleByViewportHalfSize(sead::Vector2f* out, const sead::Vector2f& pos);

/// Computes the world-space ray direction corresponding to @a screen_pos and writes it to
/// @a out_dir. Returns whether a direction could be computed.
bool calcScreenPosToWorldRayDir(const sead::Vector2f& screen_pos, sead::Vector3f* out_dir);

}  // namespace uking::act

namespace cam {

/// Writes the current camera position to @a out. Returns whether a camera was found.
bool getCameraPositionMaybe(sead::Vector3f* out);

}  // namespace cam
