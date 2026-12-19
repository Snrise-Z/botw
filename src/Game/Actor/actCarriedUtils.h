#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace uking::act {

class HeldState;

/// Writes the offset that the lift center of the actor @a state belongs to must be shifted by,
/// given the actor's matrix @a mtx, to @a out_shift.
void calcLiftCenterOffsetShift(HeldState* state, sead::Vector3f* out_shift,
                               const sead::Matrix34f& mtx);

/// Moves the matrix of the actor @a state towards the lift offset at the rotation speed
/// @a rot_speed and the movement speed @a move_speed (in metres per second).
/// Returns whether the matrix reached the lift offset.
bool moveCarriedMtxTowardsLiftOffsetMaybe(HeldState* state, f32 rot_speed, f32 move_speed);

}  // namespace uking::act
