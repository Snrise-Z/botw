#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The pose and lens setup of a camera: where it is, what it looks at and the projection
/// parameters. Used both for the camera's control state and for the saved camera states of
/// the event camera actions.
struct CameraState {
    CameraState();

    void set(const sead::Vector3f& pos, const sead::Vector3f& at, const sead::Vector3f& up,
             f32 fovy, f32 twist, f32 aspect, f32 near, f32 far);
    f32 calcDistanceToFitInView(const sead::Vector3f& world, f32 horizontal_scale,
                                f32 vertical_scale) const;
    bool transformWorldToView(const sead::Vector3f& world, sead::Vector3f* view) const;
    bool makeLookAtMtx(sead::Matrix34f* out) const;
    f32 calcNearPlaneRadius(f32 margin) const;
    void calcNearPlaneCenter(sead::Vector3f* out) const;
    f32 calcPitchDeg() const;
    f32 calcYawDeg() const;
    f32 getTwistDeg() const;
    void getInvalidFlags(u32* out) const;

    // 0x00
    sead::Vector3f mPos;
    // 0x0c
    sead::Vector3f mAt;
    // 0x18
    sead::Vector3f mUp;
    // 0x24
    f32 mFovy;
    // 0x28
    f32 mTwist;
    // 0x2c
    f32 mAspect;
    // 0x30
    f32 mNear;
    // 0x34
    f32 mFar;
};

KSYS_CHECK_SIZE_NX150(CameraState, 0x38);

}  // namespace uking::act
