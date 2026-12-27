#include "KingSystem/Graphics/aglViewFrustumCulling.h"

#include <gfx/seadProjection.h>
#include <math/seadMathCalcCommon.h>

namespace agl::cull {

namespace {

f32 transformCoord(const sead::Matrix34f& view, s32 row, const sead::Vector3f& pos) {
    const auto& axis = view.m[row];
    return pos.x * axis[0] + pos.y * axis[1] + pos.z * axis[2] + axis[3];
}

inline bool insideSidePlanes(const ViewFrustumCulling& frustum, const sead::Vector3f& pos,
                             f32 radius, f32 view_z) {
    const sead::Vector3f center(transformCoord(frustum.mViewMatrix, 0, pos),
                                transformCoord(frustum.mViewMatrix, 1, pos), view_z);
    const auto inside = [&](s32 i) {
        return center.dot(frustum.mViewPlaneNormals[i]) - frustum.mViewPlaneOffsets[i] < radius;
    };
    return inside(0) && inside(1) && inside(2) && inside(3);
}

}  // namespace

// NON_MATCHING: The world-space Z coordinate is loaded earlier when computing view X and Y.
bool ViewFrustumCulling::isInsideExceptFar(const sead::Vector3f& pos, f32 radius,
                                           f32 view_z) const {
    if (-view_z < mNearDistance - radius)
        return false;
    return insideSidePlanes(*this, pos, radius, view_z);
}

// NON_MATCHING: The center and the third view row are loaded in the opposite order.
bool ViewFrustumCulling::isInside(const sead::Vector3f& pos, f32 radius) const {
    const f32 view_z = transformCoord(mViewMatrix, 2, pos);
    if (-view_z < mNearDistance - radius || mFarDistance < -view_z - radius)
        return false;
    return insideSidePlanes(*this, pos, radius, view_z);
}

// NON_MATCHING: The matrix and center loads are scheduled differently around the depth store.
bool ViewFrustumCulling::isInside(const sead::Vector3f& pos, f32 radius, f32* view_z) const {
    *view_z = transformCoord(mViewMatrix, 2, pos);
    if (-*view_z < mNearDistance - radius || mFarDistance < -*view_z - radius)
        return false;
    return insideSidePlanes(*this, pos, radius, *view_z);
}

bool ViewFrustumCulling::isInside(const sead::Vector3f& min, const sead::Vector3f& max) const {
    if (mMax.x < min.x || max.x < mMin.x || mMax.y < min.y || max.y < mMin.y || mMax.z < min.z ||
        max.z < mMin.z)
        return false;

    for (const auto& plane : mPlanes) {
        const f32 x = plane.x > 0.0f ? min.x : max.x;
        const f32 y = plane.y > 0.0f ? min.y : max.y;
        const f32 z = plane.z > 0.0f ? min.z : max.z;
        if (plane.w + (plane.x * x + plane.y * y + plane.z * z) > 0.0f)
            return false;
    }
    return true;
}

// NON_MATCHING: The view bounds are initialized before the planes, and their limits are reused
// for the initial world bounds instead of emitting two sets of constant stores.
ViewFrustumCulling::ViewFrustumCulling() {
    for (auto& plane : mPlanes) {
        const auto& normal = sead::Vector3f::ex;
        plane.set(normal.x, normal.y, normal.z, 0.0f);
    }
    mMin = mViewBounds.getMin();
    mMax = mViewBounds.getMax();
    update(sead::Matrix34f::ident,
           sead::DirectProjection(sead::Matrix44f::ident, sead::Graphics::cDevicePosture_Same));
}

void ViewFrustumCulling::update(const sead::Matrix34f& view, const sead::Projection& projection) {
    mViewMatrix = view;
    mInvViewMatrix.setInverse(view);
    update(projection);
}

void ViewFrustumCulling::update(const sead::Matrix34f& view) {
    mViewMatrix = view;
    mInvViewMatrix.setInverse(view);
    update_();
}

void ViewFrustumCulling::update(const sead::Matrix34f& view, const sead::Matrix44f& projection,
                                f32 near, f32 far, f32 fovy, f32 aspect,
                                const sead::Vector2f& offset) {
    mViewMatrix = view;
    mInvViewMatrix.setInverse(view);
    update(projection, near, far, fovy, aspect, offset);
}

void ViewFrustumCulling::update(const sead::Projection& projection) {
    // Direct projections derive their clipping distances and field of view from the matrix.
    if (sead::IsDerivedFrom<sead::DirectProjection>(&projection))
        const_cast<sead::Projection&>(projection).updateAttributesForDirectProjection();

    sead::Vector2f offset;
    projection.getOffset(&offset);
    update(projection.getProjectionMatrix(), projection.getNear(), projection.getFar(),
           projection.getFovy(), projection.getAspect(), offset);
}

void ViewFrustumCulling::update(const sead::Matrix44f& projection, f32 near, f32 far, f32 fovy,
                                f32 aspect, const sead::Vector2f& offset) {
    mProjectionMatrix = projection;
    mNearDistance = near;
    mFarDistance = far;
    mFovy = fovy;
    mAspect = aspect;
    mOffset = offset;
    mIsPerspective = fovy > 0.0f;
    mInvProjectionMatrix.setInverse(mProjectionMatrix);

    // Each ring starts at the lower left and winds clockwise, near ring first.
    const sead::Vector4f clip[8] = {
        {-1, -1, -1, 1}, {-1, 1, -1, 1}, {1, 1, -1, 1}, {1, -1, -1, 1},
        {-1, -1, 1, 1},  {-1, 1, 1, 1},  {1, 1, 1, 1},  {1, -1, 1, 1},
    };
    sead::Vector3f corners[8];
    for (s32 i = 0; i < 8; ++i) {
        const auto& p = clip[i];
        const auto project = [&](s32 row) {
            const auto& m = mInvProjectionMatrix;
            return p.x * m(row, 0) + p.y * m(row, 1) + p.z * m(row, 2) + p.w * m(row, 3);
        };
        const sead::Vector4f point(project(0), project(1), project(2), project(3));
        const f32 inv_w = 1.0f / point.w;
        corners[i].set(point.x * inv_w, point.y * inv_w, point.z * inv_w);
    }

    if (mIsPerspective) {
        mTanFovy = sead::Mathf::tan(mFovy);
        mTanHalfFovy = sead::Mathf::tan(mFovy * 0.5f);
        mLodDistanceScale = 1.0f / mTanHalfFovy;
    } else {
        mTanFovy = corners[1].y - corners[0].y;
        mTanHalfFovy = mTanFovy;
        mLodDistanceScale = 1.0f;
    }

    const auto set_normal = [&](s32 plane, s32 start, s32 end, s32 far_corner) {
        const auto& base = corners[far_corner];
        mViewPlaneNormals[plane].setCross(corners[start] - base, corners[end] - base);
        mViewPlaneNormals[plane].normalize();
    };
    set_normal(0, 0, 1, 4);
    set_normal(2, 1, 2, 5);
    set_normal(1, 2, 3, 6);
    set_normal(3, 3, 0, 7);
    mViewPlaneOffsets[0] = corners[0].dot(mViewPlaneNormals[0]);
    mViewPlaneOffsets[1] = corners[2].dot(mViewPlaneNormals[1]);
    mViewPlaneOffsets[2] = corners[1].dot(mViewPlaneNormals[2]);
    mViewPlaneOffsets[3] = corners[3].dot(mViewPlaneNormals[3]);

    mViewBounds.setUndef();
    for (s32 i = 0; i < 8; ++i) {
        mViewBounds.addPoint(corners[i]);
        mViewCorners[i] = corners[i];
    }
    update_();
}

// NON_MATCHING: The world bounds accumulate in a local box rather than in the two members.
// The rotated normals also use different temporaries during normalization.
void ViewFrustumCulling::update_() {
    sead::BoundBox3f bounds;
    sead::Vector3f corners[8];
    for (s32 i = 0; i < 8; ++i) {
        corners[i].setMul(mInvViewMatrix, mViewCorners[i]);
        bounds.addPoint(corners[i]);
    }
    mMin = bounds.getMin();
    mMax = bounds.getMax();

    // The world-space plane order is left, right, near, far, top, bottom.
    sead::Vector3f normals[6];
    normals[0].setRotated(mInvViewMatrix, mViewPlaneNormals[0]);
    normals[1].setRotated(mInvViewMatrix, mViewPlaneNormals[1]);
    normals[2].setRotated(mInvViewMatrix, sead::Vector3f::ez);
    normals[3].setRotated(mInvViewMatrix, -sead::Vector3f::ez);
    normals[4].setRotated(mInvViewMatrix, mViewPlaneNormals[2]);
    normals[5].setRotated(mInvViewMatrix, mViewPlaneNormals[3]);
    for (auto& normal : normals)
        normal.normalize();

    mPlanes[0].w = -corners[0].dot(normals[0]);
    mPlanes[1].w = -corners[2].dot(normals[1]);
    mPlanes[2].w = -corners[0].dot(normals[2]);
    mPlanes[3].w = -corners[4].dot(normals[3]);
    mPlanes[4].w = -corners[1].dot(normals[4]);
    mPlanes[5].w = -corners[3].dot(normals[5]);
    for (s32 i = 0; i < 6; ++i) {
        auto& normal = normals[i];
        if (!sead::Mathf::equalsEpsilon(normal.length(), 1.0f, 0.0001f))
            normal = sead::Vector3f::ez;
        mPlanes[i].x = normal.x;
        mPlanes[i].y = normal.y;
        mPlanes[i].z = normal.z;
    }
}

}  // namespace agl::cull
