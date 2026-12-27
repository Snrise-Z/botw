#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEventPolarCoord : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventPolarCoord, CameraEvent)
public:
    explicit CameraEventPolarCoord(const InitArg& arg);
    ~CameraEventPolarCoord() override;

protected:
    /// Reads the parameters that control the polar coordinate camera.
    virtual void initParams();
    /// Returns whether the event camera may start.
    virtual bool canStart();
    /// Updates the actors the camera is looking at.
    virtual void updateTargetActors();
    /// Applies the revision mode to the camera.
    virtual void applyReviseModeMaybe();
    /// Returns the latitude offset of the camera in degrees.
    virtual f32 getLatitude();
    /// Returns the longitude offset of the camera in degrees.
    virtual f32 getLongitude();
    /// Returns the distance from the look-at point.
    virtual f32 getRadius();
    /// Returns the field of view in radians.
    virtual f32 getFovy();
    /// Writes the position the camera looks at to @a out.
    virtual void getAtPos(sead::Vector3f* out);
    /// Writes the direction from the first to the second target actor to @a dir.
    virtual void calcActorDir(sead::Vector3f* dir);
    /// Returns whether the camera should jump to its target immediately.
    virtual bool isInstant();
    /// Returns how much of the interpolation is left, in the 0..1 range.
    virtual f32 getRemainingRate();
    /// Returns the link of the actor collisions should be ignored for.
    virtual ksys::act::BaseProcLink* getIgnoreCollisionActorLink();

    virtual void enterEventImpl_() override;
    virtual void calcEventImpl_() override;

    // Smoothed targets and the initial camera's offsets from those targets.
    sead::Vector3f mTargetAt;
    sead::Vector3f mAtOffset;
    f32 mTargetLatitude;
    f32 mLatitudeOffset;
    f32 mTargetLongitude;
    f32 mLongitudeOffset;
    f32 mTargetRadius = 0.0f;
    f32 mRadiusOffset = 0.0f;
    f32 mTargetFovy = 0.0f;
    f32 mFovyOffset = 0.0f;
    f32 mTargetTwist = 0.0f;
    f32 mTwistOffset = 0.0f;
    s32 mTargetWaitFrames = 0;
    bool mStarted = false;
    bool mInterpolating = true;
};
KSYS_CHECK_SIZE_NX150(CameraEventPolarCoord, 0x98);

inline CameraEventPolarCoord::~CameraEventPolarCoord() = default;

}  // namespace uking::action
