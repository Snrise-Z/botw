#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

namespace sead {
class LookAtCamera;
class PerspectiveProjection;
class Viewport;
}  // namespace sead

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::map {
class Object;
}  // namespace ksys::map

namespace uking::act {

/// Scales @a pos (a position in the [-1, 1] screen space) by the half size of the viewport and
/// writes the result to @a out.
void scaleByViewportHalfSize(sead::Vector2f* out, const sead::Vector2f& pos);

/// Computes the world-space ray direction corresponding to @a screen_pos and writes it to
/// @a out_dir. Returns whether a direction could be computed.
bool calcScreenPosToWorldRayDir(const sead::Vector2f& screen_pos, sead::Vector3f* out_dir);

/// Returns the game's default camera, or null if it does not exist yet.
sead::LookAtCamera* getDefaultCamera();

/// Writes the left/right camera stick input to @a out, or zero if there is none.
void getCameraStickInput(sead::Vector2f* out);
f32 getCameraStickYSign();
f32 getCameraStickXSign();

/// Fills @a projection with the projection of the current camera.
/// @return whether the default camera exists.
bool getCurrentCameraProjection(sead::PerspectiveProjection* projection);

/// Returns the viewport used to project world positions onto the screen, or null if there is none.
sead::Viewport* getViewport();

/// Returns whether any element of @a mtx is NaN, i.e. the matrix is unusable.
bool isInvalidMtx(const sead::Matrix34f& mtx);

/// Returns whether any component of @a vec is NaN or out of range, i.e. the vector is unusable.
bool isInvalidVec(const sead::Vector3f& vec);

/// Wraps @a angle (in degrees) into the [-180, 180] range.
f32 normalizeAngleDeg(f32 angle);
f32 getOppositeAngleDeg(const f32& angle);

/// Computes the cosine of an angle expressed in degrees.
f32 calcCosDeg(const f32& angle);

/// Clamps a latitude (in degrees) to the range the polar coordinate camera allows.
f32 clampLatitudeDeg(f32 latitude);

void sortMinMax(f32 a, f32 b, f32* out_min, f32* out_max);

/// Clamps and orders the two latitude bounds.
void clampLatitudeRangeDeg(f32 min, f32 max, f32* out_min, f32* out_max);

/// Clamps @a distance to the minimum the polar coordinate camera allows.
f32 clampMinDistanceMaybe(f32 distance);

/// Clamps @a fovy (in radians) to the range the polar coordinate camera allows.
f32 clampFovyRad(f32 fovy);

/// Acquires the player's mount through PlayerInfo's horse link, also used for the motorcycle.
/// The body (0x7100926a9c) has not been decompiled yet; only its signature is known.
bool acquirePlayerHorseForCamera(ksys::act::ActorLinkConstDataAccess* accessor);
bool isPlayerInHorseRideState();

/// Writes the world matrix of @a actor for the camera and returns whether it could be computed.
/// The body (at 0x71009258b0) has not been decompiled yet; only its signature is known.
bool tryGetActorMtxForCamera(ksys::act::Actor* actor, sead::Matrix34f* mtx);

struct CameraSnapshotState;
struct CameraState;

/// Copies the saved state only if the snapshot is valid.
bool getCameraSnapshotStateMaybe(const CameraSnapshotState* snapshot, CameraState* state);

/// Rebuilds the up direction from the line of sight and the camera's twist angle.
void updateCameraUpFromTwist(CameraState* state);

/// Converts distance, latitude and longitude to a Cartesian vector.
sead::Vector3f calcVectorFromPolarCoord(const sead::Vector3f& polar);

void initPolarCoord(sead::Vector3f* out, f32 distance, f32 latitude, f32 longitude);

/// Clears the angles and then computes the polar coordinates of the vector.
void initPolarCoordFromVector(sead::Vector3f* out, const sead::Vector3f& vec);

/// Writes the polar coordinates (distance, latitude, longitude) of @a vec to @a out.
/// The body (at 0x71009228b0) has not been decompiled yet; only its signature is known.
void setPolarCoordFromVector(sead::Vector3f* out, const sead::Vector3f& vec);

/// Finds the actor or pre-placed map object with the given @a name and @a unique_name that is
/// nearest to the camera of @a actor. If an actor is found, @a actor_delegate is called with an
/// accessor to it; otherwise @a object_delegate is called with the map object.
/// The body (at 0x71009248d4) has not been decompiled yet; only its signature is known.
void findActorOrPreActorByNameNearCamera(
    ksys::act::Actor* actor, const sead::SafeString& name, const sead::SafeString& unique_name,
    sead::IDelegate1<ksys::act::ActorLinkConstDataAccess*>* actor_delegate,
    sead::IDelegate1<ksys::map::Object*>* object_delegate);

s32 getEventCameraWaitTimeoutFramesMaybe();

/// Returns whether @a idx refers to an existing camera save point.
/// The body (at 0x710079be9c) has not been decompiled yet; only its signature is known.
bool isValidCameraSavePointIdxMaybe(s32 idx);

void setCameraStateFlags(u32* flags, u32 mask);
void clearCameraStateFlags(u32* flags, u32 mask);

/// Returns whether none of the bits in @a mask are set in @a flags.
bool testFlags32None_0(u32* flags, u32 mask);

}  // namespace uking::act

namespace cam {

/// Writes the current camera position to @a out. Returns whether a camera was found.
bool getCameraPositionMaybe(sead::Vector3f* out);

/// Writes the direction the current camera is looking in to @a out. Returns whether a camera was
/// found.
bool getCameraLookVectorMaybe(sead::Vector3f* out);

/// Returns whether @a pos is inside the current camera's view frustum.
/// The body (0x7100d8c4f8) has not been decompiled yet; only its signature is known.
bool isInCameraFrustum(const sead::Vector3f& pos);

}  // namespace cam
