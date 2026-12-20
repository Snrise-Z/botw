#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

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

    // 0x4c
    // Two vectors, four cached angles and some flags written by calcEventImpl_; not used by the
    // player variants yet, so the whole region is left unnamed.
    u8 _4c[0x48];
};

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that derive from it (e.g. ~CameraEventPolarCoordPlayer), like in the original. The
// translation unit that owns the vtable expands it out of line so the standalone complete-object
// destructor is still emitted.
#ifndef CAMERA_EVENT_POLAR_COORD_EMIT_OUT_OF_LINE_DTOR
inline CameraEventPolarCoord::~CameraEventPolarCoord() = default;
#endif

}  // namespace uking::action
