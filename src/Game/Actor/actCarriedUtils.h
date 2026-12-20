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

/// Registers the contact point callback that disables the carried actor's collisions with
/// dynamic bodies and moving trolleys on @a state's body.
void registerCarriedContactPointCallbackMaybe(HeldState* state);

/// Unregisters the contact point callback that was registered by
/// registerCarriedContactPointCallbackMaybe.
void unregisterCarriedContactPointCallbackMaybe(HeldState* state);

/// Returns the delta time of the frame, scaled by the time factor of the carrier that carries the
/// actor of @a state, or 1.0 if the actor has no carrier
/// (0x7100e4e3cc).
f32 getCarrierScaledDeltaTimeMaybe(HeldState* state);

}  // namespace uking::act
