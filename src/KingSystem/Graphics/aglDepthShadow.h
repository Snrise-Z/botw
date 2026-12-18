#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadSphere.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <type_traits>

#include "KingSystem/Graphics/aglDepthShadowUnit.h"
#include "KingSystem/Graphics/aglShadowMap.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace agl::sdw {

/// A depth shadow manager.
class DepthShadow {
public:
    /// The argument a depth shadow passes to its callback while its shadow map is being drawn.
    struct CallbackArg;

    /// The settings a depth shadow is created with.
    struct CreateArg {
        s32 mCascadeNum;  // 0x00
    };

    DepthShadow();
    ~DepthShadow();

    void initialize(const CreateArg& arg, sead::Heap* heap);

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

public:
    /// The number of cascades the shadow was initialized with.
    s32 mCascadeNum = 0;  // 0x240

private:
    u8 _244[0x2a0 - 0x244];

public:
    /// The bounding calculation type of the shadow, cached from the parameter of the same name.
    u32 mBoundingCalcType;  // 0x2a0

private:
    u8 _2a4[0x320 - 0x2a4];

public:
    /// The depth range of the cascades; cascade @a i spans entries @a i and @a i + 1.
    f32* mCascadeDepthRanges;  // 0x320

private:
    u8 _328[0x368 - 0x328];

public:
    /// The near/far margin of each cascade, one entry per cascade.
    f32* mCascadeNearFarMargins;  // 0x368

private:
    u8 _370[0x378 - 0x370];

public:
    // 0x378
    sead::Buffer<DepthShadowUnit> mUnits;

    /// The cascade of @a index; cascades past the end use the first one.
    const DepthShadowUnit& getUnit(s32 index) const {
        return static_cast<u32>(index) < static_cast<u32>(mUnits.size()) ?
                   *mUnits.unsafeGet(index) :
                   mUnits.front();
    }

    DepthShadowUnit& getUnit(s32 index) {
        return static_cast<u32>(index) < static_cast<u32>(mUnits.size()) ?
                   *mUnits.unsafeGet(index) :
                   mUnits.front();
    }

    // 0x388
    ShadowMap mShadowMap;

private:
    u8 _1478[0x14f0 - 0x1478];

public:
    /// The delegate that is run while the shadow map is drawn, or null if none is bound.
    sead::IDelegate1<const CallbackArg&>* mpCallback;  // 0x14f0
    /// Uninitialized storage for the delegate that mpCallback points to. The owner of the shadow
    /// constructs its own delegate in it and stores the result in mpCallback.
    u64 mCallbackStorage[4];  // 0x14f8

private:
    u8 _1518[0x1520 - 0x1518];
};
KSYS_CHECK_SIZE_NX150(DepthShadow, 0x1520);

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

// NON_MATCHING: register allocation and instruction scheduling differ; the original recomputes the
// cascade unit address for every bound update. The logic is identical.
template <typename T>
sead::BitFlag<u32> DepthShadow::checkAndUpdateLightSpace_(const T& bounding, int cascadeIdx,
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
