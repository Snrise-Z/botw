#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadPlane3.h>
#include <math/seadSphere.h>
#include <type_traits>

namespace agl::sdw {

/// One shadow-map cascade unit. Holds the clip planes and light-space bounds of a cascade along
/// with the function used to convert a bounding volume into light space.
class DepthShadowUnit {
public:
    static constexpr s32 cMaxClipPlaneNum = 24;

    /// Converts a bounding volume into a light-space bounding box.
    void convBoundingToLightSpaceDirectional_(sead::BoundBox3f* box,
                                              const sead::Sphere<sead::Vector3f>& bounding) const;
    void convBoundingToLightSpaceDirectional_(sead::BoundBox3f* box,
                                              const sead::BoundBox3f& bounding) const;

    /// Checks whether the bounding volume is inside all of the unit's clip planes.
    template <typename T>
    bool isInsideClipPlanes_(const T& bounding) const;

    // 0x00: polymorphic base subobject (parameter object) that is not needed yet.
    u8 _00[0x30];
    // 0x30: polymorphic base subobject that owns the conversion function pointers.
    u8 _30[0x38 - 0x30];
    // 0x38: converts a Sphere volume into light space.
    void (DepthShadowUnit::*mpConvBoundingSphere)(sead::BoundBox3f*,
                                                  const sead::Sphere<sead::Vector3f>&) const;
    // 0x48: converts a box volume into light space.
    void (DepthShadowUnit::*mpConvBoundingBox)(sead::BoundBox3f*, const sead::BoundBox3f&) const;

    // 0x58: parameter and frustum data that is not needed by the bounding checks yet.
    u8 _58[0x70 - 0x58];
    /// True if the cascade is drawn with a uniform matrix instead of a per-draw one.
    u32 mUseUniformMtx;  // 0x70
    u8 _74[0x278 - 0x74];
    /// The view matrix this cascade's shadow is drawn with.
    sead::Matrix34f mViewMatrix;  // 0x278
    /// The projection matrix this cascade's shadow is drawn with.
    sead::Matrix44f mProjectionMatrix;  // 0x2a8
    /// The matrix the shadow map of this cascade is sampled through; it projects a world position
    /// into the shadow map texture space.
    sead::Matrix44f mShadowProjMatrix;  // 0x2e8
    u8 _328[0x3e0 - 0x328];             // 0x328

    // 0x3e0: light-space bounding boxes, one per cascade.
    sead::SafeArray<sead::BoundBox3f, 3> mLightSpaceBounding;
    // 0x428
    sead::BoundBox3f _428;

    // 0x440
    s32 mClipPlaneNum = 0;
    // 0x444
    sead::SafeArray<sead::Plane3f, cMaxClipPlaneNum> mClipPlanes;

    // 0x5c4
    u8 _5c4[0x5d8 - 0x5c4];
};

template <typename T>
bool DepthShadowUnit::isInsideClipPlanes_(const T& bounding) const {
    for (s32 i = 0; i < mClipPlaneNum; i++) {
        const sead::Plane3f& plane = mClipPlanes[i];
        if constexpr (std::is_same<T, sead::Sphere<sead::Vector3f>>::value) {
            if (bounding.getRadius() <
                bounding.getCenter().dot(plane.getNormal()) - plane.getDist())
                return false;
        } else {
            sead::Vector3f corner;
            corner.x = plane.getNormal().x > 0.0f ? bounding.getMin().x : bounding.getMax().x;
            corner.y = plane.getNormal().y > 0.0f ? bounding.getMin().y : bounding.getMax().y;
            corner.z = plane.getNormal().z > 0.0f ? bounding.getMin().z : bounding.getMax().z;
            if (corner.dot(plane.getNormal()) - plane.getDist() > 0.0f)
                return false;
        }
    }
    return true;
}

}  // namespace agl::sdw
