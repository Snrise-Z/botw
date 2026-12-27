#include "Game/Actor/Camera/actCameraState.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::act {

CameraState::CameraState()
    : mPos(sead::Vector3f::zero), mAt(sead::Vector3f::ez), mUp(sead::Vector3f::ey), mFovy(1.5f),
      mTwist(0.0f), mAspect(1.7f), mNear(1.0f), mFar(100.0f) {}

void CameraState::set(const sead::Vector3f& pos, const sead::Vector3f& at, const sead::Vector3f& up,
                      f32 fovy, f32 twist, f32 aspect, f32 near, f32 far) {
    mPos.set(pos);
    mAt.set(at);
    mUp.set(up);
    mFovy = fovy;
    mTwist = twist;
    mAspect = aspect;
    mNear = near;
    mFar = far;
}

// NON_MATCHING: the compiler keeps half the field of view across the first tangent call and
// schedules the horizontal maximum after the second tangent rather than before it.
f32 CameraState::calcDistanceToFitInView(const sead::Vector3f& world, f32 horizontal_scale,
                                         f32 vertical_scale) const {
    sead::Vector3f view = sead::Vector3f::zero;
    transformWorldToView(world, &view);

    // Leave half a unit between the point and the near plane before fitting the field of view.
    f32 shift = 0.0f;
    const f32 depth = view.z - 0.5f;
    if (depth < mNear) {
        shift = mNear - depth;
        view.z += shift;
    }

    const f32 half_fovy = mFovy * 0.5f;
    const f32 tan_x = sead::Mathf::tan(half_fovy * mAspect * horizontal_scale);
    const f32 dx = tan_x <= 0.0f ? 0.0f : -(view.z - sead::Mathf::abs(view.x) / tan_x);
    const f32 tan_y = sead::Mathf::tan(half_fovy * vertical_scale);
    const f32 dy = tan_y <= 0.0f ? 0.0f : -(view.z - sead::Mathf::abs(view.y) / tan_y);
    return shift + sead::Mathf::max3(0.0f, dx, dy);
}

bool CameraState::transformWorldToView(const sead::Vector3f& world, sead::Vector3f* view) const {
    sead::Matrix34f matrix = sead::Matrix34f::ident;
    if (!makeLookAtMtx(&matrix))
        return false;
    matrix.invert();
    *view = world;
    view->mul(matrix);
    return true;
}

// NON_MATCHING: the forward vector's X and Z components use opposite temporary registers.
bool CameraState::makeLookAtMtx(sead::Matrix34f* out) const {
    auto forward = mAt - mPos;
    if (forward.normalize() == 0.0f)
        return false;
    if (mUp == sead::Vector3f(0.0f, 0.0f, 0.0f))
        return false;

    sead::Vector3f right;
    right.setCross(mUp, forward);
    if (right.normalize() == 0.0f)
        return false;
    sead::Vector3f up;
    up.setCross(forward, right);
    if (up.normalize() == 0.0f)
        return false;

    out->setBase(0, right);
    out->setBase(1, up);
    out->setBase(2, forward);
    out->setTranslation(mPos);
    return true;
}

f32 CameraState::calcNearPlaneRadius(f32 margin) const {
    const f32 half_height = mNear * sead::Mathf::tan(mFovy * 0.5f);
    const f32 half_width = half_height * mAspect;
    return sead::Mathf::sqrt(half_height * half_height + half_width * half_width) + margin;
}

void CameraState::calcNearPlaneCenter(sead::Vector3f* out) const {
    auto direction = mAt - mPos;
    direction.normalize();
    *out = mPos + direction * mNear;
}

f32 CameraState::calcPitchDeg() const {
    sead::Vector3f polar;
    initPolarCoordFromVector(&polar, mAt - mPos);
    return -polar.y;
}

f32 CameraState::calcYawDeg() const {
    sead::Vector3f polar;
    initPolarCoordFromVector(&polar, mAt - mPos);
    return polar.z;
}

f32 CameraState::getTwistDeg() const {
    return sead::Mathf::rad2deg(mTwist);
}

// NON_MATCHING: the scalar loads for the NaN checks are paired starting at twist rather than
// fovy, changing the scheduling of the bit tests and the load of pi.
void CameraState::getInvalidFlags(u32* out) const {
    u32 flags = 0;
    if (mPos.isNan())
        flags |= 1;
    if (mAt.isNan())
        flags |= 2;
    if (mUp.isNan())
        flags |= 4;
    if (sead::Mathf::isNan(mFovy))
        flags |= 8;
    if (sead::Mathf::isNan(mTwist))
        flags |= 0x10;
    if (sead::Mathf::isNan(mAspect))
        flags |= 0x20;
    if (sead::Mathf::isNan(mNear))
        flags |= 0x40;
    if (sead::Mathf::isNan(mFar))
        flags |= 0x80;
    if (mFovy <= 0.0f || mFovy >= sead::Mathf::pi())
        flags |= 0x100;
    if (mAspect <= 0.0f)
        flags |= 0x200;
    if (mNear <= 0.0f)
        flags |= 0x400;
    if (mFar <= 0.0f)
        flags |= 0x800;
    if (mPos == mAt)
        flags |= 0x1000;
    if (mFar <= mNear)
        flags |= 0x2000;
    if (out)
        *out = flags;
}

}  // namespace uking::act
