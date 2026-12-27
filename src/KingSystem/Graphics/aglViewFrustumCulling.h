#pragma once

#include <basis/seadTypes.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Projection;
}

namespace agl::cull {

/// Keeps view-space side planes for sphere tests and world-space planes for box tests.
class ViewFrustumCulling {
public:
    ViewFrustumCulling();
    ~ViewFrustumCulling() = default;

    void update(const sead::Matrix34f& view);
    void update(const sead::Projection& projection);
    void update(const sead::Matrix34f& view, const sead::Projection& projection);
    void update(const sead::Matrix44f& projection, f32 near, f32 far, f32 fovy, f32 aspect,
                const sead::Vector2f& offset);

    /// Sets up the frustum from the explicit terms of the view's projection.
    void update(const sead::Matrix34f& view, const sead::Matrix44f& projection, f32 near, f32 far,
                f32 fovy, f32 aspect, const sead::Vector2f& offset);

    /// True if the given sphere is inside the frustum.
    bool isInside(const sead::Vector3f& pos, float radius) const;
    bool isInside(const sead::Vector3f& pos, float radius, f32* view_z) const;

    /// Tests an axis-aligned box against the frustum bounds and its six planes.
    bool isInside(const sead::Vector3f& min, const sead::Vector3f& max) const;

    /// True if the given sphere is inside the frustum, ignoring the far plane.
    bool isInsideExceptFar(const sead::Vector3f& pos, float radius, f32 view_z) const;

    sead::Matrix34f mViewMatrix;           // 0x000
    sead::Matrix34f mInvViewMatrix;        // 0x030
    sead::Matrix44f mProjectionMatrix;     // 0x060
    sead::Matrix44f mInvProjectionMatrix;  // 0x0a0
    f32 mNearDistance;                     // 0x0e0
    f32 mFarDistance;                      // 0x0e4
    f32 mFovy;                             // 0x0e8
    f32 mAspect;                           // 0x0ec
    f32 mTanFovy;                          // 0x0f0
    /// The tangent of half the vertical field of view, or the frustum height for an orthographic
    /// projection.
    f32 mTanHalfFovy;       // 0x0f4
    f32 mLodDistanceScale;  // 0x0f8
    /// The projection offset that is applied to the frustum.
    sead::Vector2f mOffset;  // 0x0fc
    /// The four frustum side planes in view space; the matching entry of mViewPlaneOffsets
    /// holds each plane's offset.
    sead::Vector3f mViewPlaneNormals[4];  // 0x104
    f32 mViewPlaneOffsets[4];             // 0x134
    sead::Vector3f mViewCorners[8];       // 0x144
    sead::Vector4f mPlanes[6];            // 0x1a4
    sead::BoundBox3f mViewBounds;         // 0x204
    sead::Vector3f mMin;                  // 0x21c
    sead::Vector3f mMax;                  // 0x228
    bool mIsPerspective;                  // 0x234

private:
    void update_();
};

KSYS_CHECK_SIZE_NX150(ViewFrustumCulling, 0x238);

}  // namespace agl::cull
