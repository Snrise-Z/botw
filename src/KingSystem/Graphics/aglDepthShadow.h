#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadBoundBox.h>
#include <math/seadPlane.h>
#include <math/seadSphere.h>
#include <prim/seadBitFlag.h>
#include <type_traits>

namespace agl::sdw {

class DepthShadow;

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
    u8 _58[0x3e0 - 0x58];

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

/// A depth shadow manager.
class DepthShadow {
public:
    struct CallbackArg;

    template <typename T>
    sead::BitFlag<u32> checkAndUpdateLightSpaceDirectional_(const T& bounding, int cascadeIdx,
                                                            sead::BitFlag<u32> flag);

    template <typename T>
    sead::BitFlag<u32> checkAndUpdateLightSpace_(const T& bounding, int cascadeIdx,
                                                 sead::BitFlag<u32> flag);

    template <typename T>
    sead::BitFlag<u32> checkOnly_(const T& bounding, int cascadeIdx, sead::BitFlag<u32> flag);

    template <typename T>
    sead::BitFlag<u32> noCheck_(const T& bounding, int cascadeIdx, sead::BitFlag<u32> flag);

private:
    u8 _00[0x240];
    // 0x240
    s32 mCascadeNum = 0;
    u8 _244[0x378 - 0x244];
    // 0x378
    sead::Buffer<DepthShadowUnit> mUnits;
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

// NON_MATCHING: register allocation and instruction scheduling differ; the original recomputes the
// cascade unit address for every bound update. The logic is identical.
template <typename T>
sead::BitFlag<u32> DepthShadow::checkAndUpdateLightSpaceDirectional_(const T& bounding,
                                                                     int cascadeIdx,
                                                                     sead::BitFlag<u32> flag) {
    sead::BitFlag<u32> result;
    sead::BoundBox3f converted;
    bool hasConverted = false;

    for (s32 i = 0; i < mCascadeNum; i++) {
        if (flag.isOnBit(i))
            continue;

        DepthShadowUnit& unit = mUnits[i];

        if constexpr (std::is_same<T, sead::Sphere<sead::Vector3f>>::value) {
            if (bounding.getRadius() <= 0.0f)
                continue;
        }

        if (!unit.isInsideClipPlanes_(bounding))
            continue;

        if (!hasConverted) {
            if constexpr (std::is_same<T, sead::Sphere<sead::Vector3f>>::value)
                (unit.*unit.mpConvBoundingSphere)(&converted, bounding);
            else
                (unit.*unit.mpConvBoundingBox)(&converted, bounding);
            hasConverted = true;
        }

        sead::BoundBox3f& bound = unit.mLightSpaceBounding[cascadeIdx];
        if (bound.mMin.x > converted.mMin.x)
            bound.mMin.x = converted.mMin.x;
        if (bound.mMin.y > converted.mMin.y)
            bound.mMin.y = converted.mMin.y;
        if (bound.mMin.z > converted.mMin.z)
            bound.mMin.z = converted.mMin.z;
        if (bound.mMax.x < converted.mMax.x)
            bound.mMax.x = converted.mMax.x;
        if (bound.mMax.y < converted.mMax.y)
            bound.mMax.y = converted.mMax.y;
        if (bound.mMax.z < converted.mMax.z)
            bound.mMax.z = converted.mMax.z;

        result.setBit(i);
    }

    return result;
}

// NON_MATCHING: inlined from checkAndUpdateLightSpaceDirectional_, so it only differs from the
// original in register allocation.
template <typename T>
sead::BitFlag<u32> DepthShadow::checkAndUpdateLightSpace_(const T& bounding, int cascadeIdx,
                                                          sead::BitFlag<u32> flag) {
    return checkAndUpdateLightSpaceDirectional_(bounding, cascadeIdx, flag);
}

template <typename T>
sead::BitFlag<u32> DepthShadow::checkOnly_(const T& bounding, int cascadeIdx,
                                           sead::BitFlag<u32> flag) {
    if constexpr (std::is_same<T, sead::Sphere<sead::Vector3f>>::value) {
        if (mCascadeNum < 1)
            return {};
        if (bounding.getRadius() <= 0.0f)
            return {};
    }

    sead::BitFlag<u32> result;
    for (s32 i = 0; i < mCascadeNum; i++) {
        if (flag.isOnBit(i))
            continue;

        DepthShadowUnit& unit = mUnits[i];
        if (unit.isInsideClipPlanes_(bounding))
            result.setBit(i);
    }

    return result;
}

template <typename T>
sead::BitFlag<u32> DepthShadow::noCheck_(const T& bounding, int cascadeIdx,
                                         sead::BitFlag<u32> flag) {
    sead::BitFlag<u32> result;
    for (s32 i = 0; i < mCascadeNum; i++) {
        u32 bit = sead::BitFlag<u32>::makeMask(i);
        if (flag.isOnBit(i))
            bit = 0;
        result.set(bit);
    }
    return result;
}

}  // namespace agl::sdw
