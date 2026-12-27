#include "KingSystem/Graphics/aglDepthShadowUnit.h"

#include <math/seadMathCalcCommon.h>

namespace agl::sdw {

namespace {

// Near, far, left, right, top and bottom faces of the two rings of frustum corners.
constexpr s32 cFaceCorners[6][4] = {
    {3, 7, 6, 2}, {1, 5, 4, 0}, {0, 4, 7, 3}, {2, 6, 5, 1}, {7, 4, 5, 6}, {2, 1, 0, 3},
};

inline bool isUnit(f32 value) {
    return sead::Mathf::equalsEpsilon(value, 1.0f, 10.0f * sead::Mathf::epsilon());
}

inline bool normalizePlaneNormal(sead::Vector3f& normal) {
    const f32 length = normal.normalize();
    if (length <= 0.0f || sead::Mathf::isNan(length))
        return false;
    return isUnit(normal.squaredLength());
}

}  // namespace

// The next slot holds the candidate even when it is rejected or merged with an existing plane.
inline void DepthShadowUnit::commitClipPlane_(const sead::Plane3f& candidate) {
    for (s32 i = 0; i < mClipPlaneNum; ++i) {
        auto& plane = mClipPlanes[i];
        if (isUnit(candidate.getNormal().dot(plane.getNormal()))) {
            plane.setDist(sead::Mathf::max(candidate.getDist(), plane.getDist()));
            return;
        }
    }
    mClipPlanes[mClipPlaneNum] = candidate;
    ++mClipPlaneNum;
}

// NON_MATCHING: The corner loop reloads inverse matrix elements from the stack instead of
// keeping them live. The face normals and the plane merge use different temporaries.
void DepthShadowUnit::addCasterClipPlanes_(const sead::Matrix34f& view,
                                           const sead::Matrix44f& projection,
                                           const sead::Vector3f* light_dir, f32 near_z, f32 far_z,
                                           bool sweep) {
    sead::Matrix44f inverse;
    inverse.setInverse(projection);
    sead::Matrix34f inv_view;
    inv_view.setInverse(view);
    sead::Vector3f corners[8] = {
        {-1, -1, far_z}, {1, -1, far_z}, {1, -1, near_z}, {-1, -1, near_z},
        {-1, 1, far_z},  {1, 1, far_z},  {1, 1, near_z},  {-1, 1, near_z},
    };
    for (auto& corner : corners) {
        const f32 w = corner.x * inverse(3, 0) + corner.y * inverse(3, 1) +
                      corner.z * inverse(3, 2) + inverse(3, 3);
        const auto unproject = [&](s32 row) {
            return corner.x * (inverse(row, 0) / w) + corner.y * (inverse(row, 1) / w) +
                   corner.z * (inverse(row, 2) / w) + inverse(row, 3) / w;
        };
        corner.setMul(inv_view, {unproject(0), unproject(1), unproject(2)});
    }

    const auto center = (corners[0] + corners[6]) * 0.5f;
    for (s32 face = 0; face < 6; ++face) {
        const auto& indices = cFaceCorners[face];
        const auto& origin = corners[indices[0]];
        auto diagonal = corners[indices[2]] - origin;
        diagonal.normalize();
        auto edge = corners[indices[1]] - origin;
        edge.normalize();
        auto normal = diagonal.cross(edge);
        if (!normalizePlaneNormal(normal))
            continue;

        auto& plane = mClipPlanes[mClipPlaneNum];
        plane = sead::Plane3f(normal, normal.dot(origin));
        if (center.dot(plane.getNormal()) - plane.getDist() > 0.0f)
            plane = sead::Plane3f(-plane.getNormal(), -plane.getDist());
        if (!light_dir || light_dir->dot(plane.getNormal()) > -0.001f)
            commitClipPlane_(plane);
        if (light_dir && sweep)
            addCasterClipPlanesSweepDir_(*light_dir, corners, face, plane.getNormal());
    }
}

// NON_MATCHING: The shared rejection exit precedes the corner tests, and the four face
// indices are loaded in different groups.
void DepthShadowUnit::addCasterClipPlanesSweepDir_(const sead::Vector3f& light_dir,
                                                   const sead::Vector3f* corners, s32 face,
                                                   const sead::Vector3f& face_normal) {
    auto tangent = light_dir.cross(face_normal);
    tangent.normalize();
    auto normal = tangent.cross(light_dir);
    if (!normalizePlaneNormal(normal))
        return;

    // Slide the plane across the face, then check that it supports the whole frustum.
    const auto& indices = cFaceCorners[face];
    auto& plane = mClipPlanes[mClipPlaneNum];
    plane = sead::Plane3f(normal, normal.dot(corners[indices[0]]));
    for (s32 i = 1; i < 4; ++i) {
        const f32 distance = normal.dot(corners[indices[i]]);
        if (distance - plane.getDist() > 0.0f)
            plane = sead::Plane3f(normal, distance);
    }
    for (s32 i = 0; i < 8; ++i) {
        if (normal.dot(corners[i]) - plane.getDist() > 0.0f)
            return;
    }
    commitClipPlane_(plane);
}

void DepthShadowUnit::convBoundingSphereToBox(sead::BoundBox3f* box,
                                              const sead::Sphere<sead::Vector3f>& bounding) const {
    const f32 radius = bounding.getRadius();
    const sead::Vector3f extent(radius, radius, radius);
    box->set(bounding.getCenter() - extent, bounding.getCenter() + extent);
}

void DepthShadowUnit::convBoundingToLightSpaceDirectional_(
    sead::BoundBox3f* box, const sead::Sphere<sead::Vector3f>& bounding) const {
    sead::BoundBox3f bounds;
    convBoundingSphereToBox(&bounds, bounding);
    convBoundingToLightSpaceDirectional_(box, bounds);
}

void DepthShadowUnit::convBoundingToLightSpaceNotDirectional_(
    sead::BoundBox3f* box, const sead::Sphere<sead::Vector3f>& bounding) const {
    sead::BoundBox3f bounds;
    convBoundingSphereToBox(&bounds, bounding);
    convBoundingToLightSpaceNotDirectional_(box, bounds);
}

}  // namespace agl::sdw
