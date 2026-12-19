#include "gsys/gsysModelRenderUnit.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadSphere.h>

#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "gsys/gsysModelUnit.h"

namespace gsys {

ModelRenderUnit::ModelRenderUnit()
    : mModelUnit(nullptr), mPassPriority(0), mShapeIndex(0), mMaterialIndex(0), mRenderStateBit(0) {
}

ModelRenderUnit::~ModelRenderUnit() {}

bool ModelRenderUnit::initialize(const ModelUnit* unit, int unit_idx, sead::Heap* heap) {
    mModelUnit = unit;
    mMaterialIndex = unit_idx;
    mShapeIndex = unit_idx;
    return true;
}

bool ModelRenderUnit::isVisible() const {
    return true;
}

int ModelRenderUnit::getMeshNum() const {
    return 1;
}

int ModelRenderUnit::getSubMeshNum(int mesh_idx) const {
    return 1;
}

bool ModelRenderUnit::getSubMeshBoundAABB(int mesh_idx, int sub_mesh_idx,
                                          sead::BoundBox3<float>* aabb) const {
    return false;
}

void ModelRenderUnit::getBoundSphereImpl(sead::Sphere<sead::Vector3<float>>* sphere) const {
    sphere->mCenter = sead::Vector3f::zero;
    sphere->mRadius = sead::Mathf::maxNumber();
}

u32 ModelRenderUnit::getPassTextureBit() const {
    return 0;
}

bool ModelRenderUnit::calcViewFrustumCulling(int view_index, int mesh_index, int lod,
                                             const agl::cull::ViewFrustumCulling& culling,
                                             const nn::g3d::ViewVolume& view_volume, float* out) {
    return true;
}

void ModelRenderUnit::getBoundSphere(sead::Sphere<sead::Vector3<float>>* sphere) const {
    if (mModelUnit->mUnitBoundPtr == &mModelUnit->mUnitBound) {
        getBoundSphereImpl(sphere);
        return;
    }

    const sead::Sphere<sead::Vector3f>* bound = mModelUnit->mUnitBoundPtr;
    sphere->mCenter.x = bound->mCenter.x;
    sphere->mCenter.y = bound->mCenter.y;
    sphere->mCenter.z = bound->mCenter.z;
    sphere->mRadius = bound->mRadius;
}

bool ModelRenderUnit::isInsideViewFrustum(const agl::cull::ViewFrustumCulling& culling,
                                          float* out) const {
    sead::Sphere<sead::Vector3<float>> sphere(sead::Vector3f::zero, 0.0f);
    getBoundSphere(&sphere);

    const sead::Matrix34f& view_mtx = culling.mViewMatrix;
    const f32 z = view_mtx.m[2][0] * sphere.mCenter.x + view_mtx.m[2][1] * sphere.mCenter.y +
                  view_mtx.m[2][2] * sphere.mCenter.z + view_mtx.m[2][3];
    *out = z;

    const f32 neg_z = -z;
    bool visible = true;
    if (culling.mNearDistance - sphere.mRadius > neg_z) {
        visible = false;
    } else {
        const f32 x = view_mtx.m[0][0] * sphere.mCenter.x + view_mtx.m[0][1] * sphere.mCenter.y +
                      view_mtx.m[0][2] * sphere.mCenter.z + view_mtx.m[0][3];
        const f32 y = view_mtx.m[1][0] * sphere.mCenter.x + view_mtx.m[1][1] * sphere.mCenter.y +
                      view_mtx.m[1][2] * sphere.mCenter.z + view_mtx.m[1][3];

        const sead::Vector3f* normals = culling.mViewPlaneNormals;
        const f32* offsets = culling.mViewPlaneOffsets;
        visible =
            x * normals[0].x + y * normals[0].y + z * normals[0].z - offsets[0] < sphere.mRadius &&
            x * normals[1].x + y * normals[1].y + z * normals[1].z - offsets[1] < sphere.mRadius &&
            x * normals[2].x + y * normals[2].y + z * normals[2].z - offsets[2] < sphere.mRadius &&
            x * normals[3].x + y * normals[3].y + z * normals[3].z - offsets[3] < sphere.mRadius;
    }

    *out += sphere.mRadius;
    return visible;
}

}  // namespace gsys
