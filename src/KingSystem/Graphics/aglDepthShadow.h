#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadPlane3.h>
#include <math/seadSphere.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <type_traits>

#include "KingSystem/Graphics/aglDepthShadowUnit.h"
#include "KingSystem/Graphics/aglLightMatrix.h"
#include "KingSystem/Graphics/aglShadowMap.h"
#include "KingSystem/Utils/Types.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"
#include "utility/aglParameterObj.h"

namespace sead {
class Heap;
}  // namespace sead

namespace agl {
class DrawContext;
}  // namespace agl

namespace agl::sdw {

/// A depth shadow manager: the cascades of a shadow-casting light, the shadow map they are drawn
/// into and the parameters of the shadow.
class DepthShadow : public agl::utl::IParameterIO, public sead::hostio::Node {
public:
    /// The argument a depth shadow passes to its callback while its shadow map is being drawn.
    struct CallbackArg {
        /// The cascade whose shadow map is being drawn.
        s32 mCascadeIndex;  // 0x00
        /// The depth shadow that draws the cascade.
        const DepthShadow* mpDepthShadow;  // 0x08
        /// The context the shadow map is drawn with.
        DrawContext* mpDrawContext;  // 0x10
    };

    /// The settings a depth shadow is created with.
    struct CreateArg {
        s32 mCascadeNum;  // 0x00
    };

    DepthShadow();
    ~DepthShadow() override;

    /// Sets up the cascade units, the shadow map and the parameter objects.
    void initialize(const CreateArg& arg, sead::Heap* heap);

    /// Releases the shadow map buffers; @a free_full releases the full resolution ones as well.
    void freeShadowMap(bool free_full) const;
    /// Allocates the shadow map depth buffer.
    void allocShadowMap(agl::DrawContext* draw_context) const;
    /// Draws the shadow map of every cascade.
    void drawShadowMap(agl::DrawContext* draw_context) const;
    /// Copies the reduced shadow map of the cascades into the buffers the scene reads.
    void copyReducedShadowMap(agl::DrawContext* draw_context) const;

    void updatePlaneClipInfo();
    /// Builds the shadow matrices of every cascade for the camera matrices.
    void updateSceneMatrix(const sead::Matrix34f& cam_view, const sead::Matrix44f& cam_proj);
    /// Clips the bounding volume of every cascade by the plane.
    void clipByPlane(const sead::Plane3f& plane);
    /// Builds the shadow map matrices of every cascade.
    void updateShadowMatrix();

    void drawDebug(agl::DrawContext* draw_context, const sead::Matrix34f& cam_view,
                   const sead::Matrix44f& cam_proj) const;

    /// Expands the cascade's bounding box by the given bounding volume and returns the cascades the
    /// bounding volume is inside of.
    sead::BitFlag<u32> checkAndUpdateWorld_(const sead::BoundBox3f& bounding, int cascadeIdx,
                                            sead::BitFlag<u32> flag);
    sead::BitFlag<u32> checkAndUpdateWorld_(const sead::Sphere<sead::Vector3f>& bounding,
                                            int cascadeIdx, sead::BitFlag<u32> flag);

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

    /// Expands the cascade's bounding box by the bounding volume at @a cascadeIdx.
    sead::BitFlag<u32> (DepthShadow::*mpCheckBoundingBox)(const sead::BoundBox3f& bounding,
                                                          int cascadeIdx,
                                                          sead::BitFlag<u32> flag);  // 0x1d8
    sead::BitFlag<u32> (DepthShadow::*mpCheckBoundingSphere)(
        const sead::Sphere<sead::Vector3f>& bounding, int cascadeIdx,
        sead::BitFlag<u32> flag);  // 0x1e8

    /// The parameter object of the depth shadow.
    utl::ParameterObj mParamObj;  // 0x1f8

    /// The number of cascades.
    utl::Parameter<s32> mCascadeNum;  // 0x228
    /// The number of mip levels of the shadow map.
    utl::Parameter<s32> mMipLevelNum;  // 0x248
    /// Whether the depth of the shadow map is clamped.
    utl::Parameter<bool> mDepthClamp;  // 0x268
    /// Which calculation checks a bounding volume against the cascades: 0 checks the world-space
    /// bounds, 1 the light-space bounds, 2 the clip planes only and anything else always passes.
    utl::Parameter<s32> mBoundingCalcType;  // 0x288
    /// The offset of the near depth of the first cascade.
    utl::Parameter<f32> mOptimizeOffsetNear;  // 0x2a8
    /// The offset of the far depth of the last cascade.
    utl::Parameter<f32> mOptimizeOffsetFar;  // 0x2c8
    /// The width in texels of the area the cascades are stabilized for.
    utl::Parameter<s32> mStableTexelWidth;  // 0x2e8
    /// The near depth of every cascade; cascade @a i spans entries @a i and @a i + 1.
    utl::ParameterBuffer<f32> mCascadeNear;  // 0x308
    /// The distance under which two light-space points are considered the same.
    utl::Parameter<f32> mSamePointEpsilon;  // 0x330
    /// The near/far margin of every cascade.
    utl::ParameterBuffer<f32> mNearFarMarginArray;  // 0x350

    /// The cascade units.
    sead::Buffer<DepthShadowUnit> mUnits;  // 0x378

    /// The shadow map the cascades are drawn into.
    mutable ShadowMap mShadowMap;  // 0x388

    /// True when the light matrix was built from a light direction.
    bool mIsDirectional;  // 0x1478
    /// The light's view and projection matrices.
    LightMatrix mLightMatrix;  // 0x147c

    /// The delegate that is run while the shadow map is drawn, or null if none is bound.
    sead::IDelegate1<const CallbackArg&>* mpCallback;  // 0x14f0
    /// Uninitialized storage for the delegate that mpCallback points to. The owner of the shadow
    /// constructs its own delegate in it and stores the result in mpCallback.
    u64 mCallbackStorage[4];  // 0x14f8

    /// The cascades drawDebug draws debug geometry for: bit @a i enables the debug of cascade @a i
    /// and bit @a i + mUnits.size() the debug of its shadow map.
    u32 mDebugCascadeMask;  // 0x1518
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

    for (s32 i = 0; i < mCascadeNum.ref(); i++) {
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

    for (s32 i = 0; i < mCascadeNum.ref(); i++) {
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
        if (mCascadeNum.ref() < 1)
            return {};
        if (bounding.getRadius() <= 0.0f)
            return {};
    }

    sead::BitFlag<u32> result;
    for (s32 i = 0; i < mCascadeNum.ref(); i++) {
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
    for (s32 i = 0; i < mCascadeNum.ref(); i++) {
        u32 bit = sead::BitFlag<u32>::makeMask(i);
        if (flag.isOnBit(i))
            bit = 0;
        result.set(bit);
    }
    return result;
}

}  // namespace agl::sdw
