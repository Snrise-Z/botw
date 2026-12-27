#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadPlane3.h>
#include <math/seadSphere.h>
#include <math/seadVector.h>
#include <type_traits>

#include "KingSystem/Utils/Types.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterObj.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace agl::sdw {

class LightMatrix;

/// One cascade of a depth shadow: the bounding boxes and clip planes of the cascade along with the
/// shadow matrices that are built from them.
class DepthShadowUnit : public agl::utl::IParameterObj, public sead::hostio::Node {
public:
    static constexpr s32 cMaxClipPlaneNum = 24;

    DepthShadowUnit();
    ~DepthShadowUnit() override;

    void initialize(sead::Heap* heap);
    void updatePlaneClipInfo();
    /// Clips the cascade's bounding volume by the plane.
    void clipByPlane(const sead::Plane3f& plane);
    /// Builds the cascade's shadow matrices from the light matrices and the cascade's depth range.
    void updateSceneMatrix(const LightMatrix& light_matrix, const sead::Matrix34f& cam_view,
                           const sead::Matrix44f& cam_proj, f32 depth_near, f32 depth_far,
                           f32 same_point_epsilon);
    /// Fits the cascade's shadow map into the shadow map texture.
    void updateShadowMatrix(s32 shadow_map_width, s32 shadow_map_height, f32 offset_near,
                            f32 offset_far);
    void drawDebug(agl::DrawContext* draw_context, const LightMatrix& light_matrix,
                   const sead::Matrix34f& cam_view, const sead::Matrix44f& cam_proj) const;

    /// Converts a bounding volume into a light-space bounding box.
    void convBoundingToLightSpaceDirectional_(sead::BoundBox3f* box,
                                              const sead::Sphere<sead::Vector3f>& bounding) const;
    void convBoundingToLightSpaceDirectional_(sead::BoundBox3f* box,
                                              const sead::BoundBox3f& bounding) const;
    void
    convBoundingToLightSpaceNotDirectional_(sead::BoundBox3f* box,
                                            const sead::Sphere<sead::Vector3f>& bounding) const;
    void convBoundingToLightSpaceNotDirectional_(sead::BoundBox3f* box,
                                                 const sead::BoundBox3f& bounding) const;
    /// Converts a sphere into the bounding box that contains it.
    void convBoundingSphereToBox(sead::BoundBox3f* box,
                                 const sead::Sphere<sead::Vector3f>& bounding) const;

    /// Checks whether the bounding volume is inside all of the unit's clip planes.
    template <typename T>
    bool isInsideClipPlanes_(const T& bounding) const;

    // 0x38: converts a Sphere volume into light space.
    void (DepthShadowUnit::*mpConvBoundingSphere)(sead::BoundBox3f*,
                                                  const sead::Sphere<sead::Vector3f>&) const;
    // 0x48: converts a box volume into light space.
    void (DepthShadowUnit::*mpConvBoundingBox)(sead::BoundBox3f*, const sead::BoundBox3f&) const;

    /// Which calculation is used for the cascade's shadow view-projection matrix; the model scene
    /// shadow stores the use-uniform-matrix setting of the depth shadow parameter in it.
    utl::Parameter<s32> mMatrixCalcType;  // 0x58
    /// Whether the cascade draws debug geometry; set by DepthShadow::drawDebug.
    mutable bool mDebugEnable;  // 0x78
    // 0x79: the shadow frustum and the matrices of the light space.
    u8 _79[0x278 - 0x79];

    /// The view matrix this cascade's shadow is drawn with.
    sead::Matrix34f mViewMatrix;  // 0x278
    /// The projection matrix this cascade's shadow is drawn with.
    sead::Matrix44f mProjectionMatrix;  // 0x2a8
    /// The matrix the shadow map of this cascade is sampled through; it projects a world position
    /// into the shadow map texture space.
    sead::Matrix44f mShadowProjMatrix;  // 0x2e8
    // 0x328: the shadow matrices of the cascade and of the mesh it is cast by.
    u8 _328[0x398 - 0x328];

    /// The world-space bounding box of every cascade.
    sead::SafeArray<sead::BoundBox3f, 3> mWorldBounding;  // 0x398
    /// The light-space bounding box of every cascade.
    sead::SafeArray<sead::BoundBox3f, 3> mLightSpaceBounding;  // 0x3e0
    /// The light-space bounding box that contains every cascade.
    sead::BoundBox3f mCombinedBounding;  // 0x428

    /// The number of clip planes of the cascade.
    s32 mClipPlaneNum = 0;  // 0x440
    /// The clip planes the cascade's bounding volume is clipped by.
    sead::SafeArray<sead::Plane3f, cMaxClipPlaneNum> mClipPlanes;  // 0x444

    /// True when the light matrix of the cascade was built from a light direction.
    bool mIsDirectional;  // 0x5c4
    /// The offset of the area the cascade is drawn into, in shadow map texture coordinates.
    sead::Vector2f mShadowMapOffset;  // 0x5c8
    /// The size of the area the cascade is drawn into, in shadow map texture coordinates.
    sead::Vector2f mShadowMapSize;  // 0x5d0

private:
    void addCasterClipPlanes_(const sead::Matrix34f& view, const sead::Matrix44f& projection,
                              const sead::Vector3f* light_dir, f32 near_z, f32 far_z, bool sweep);
    void addCasterClipPlanesSweepDir_(const sead::Vector3f& light_dir,
                                      const sead::Vector3f* corners, s32 face,
                                      const sead::Vector3f& face_normal);
    void commitClipPlane_(const sead::Plane3f& candidate);
};
KSYS_CHECK_SIZE_NX150(DepthShadowUnit, 0x5d8);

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
