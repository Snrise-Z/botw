#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
template <typename T>
struct BoundBox3;
template <typename T>
struct Sphere;
template <typename T>
struct Vector3;
}  // namespace sead

namespace agl::cull {
class ViewFrustumCulling;
}
namespace nn::g3d {
class ViewVolume;
}

namespace gsys {

class ModelRenderCache;
class ModelUnit;

/// One renderable unit of a model.
class ModelRenderUnit {
public:
    ModelRenderUnit();
    virtual ~ModelRenderUnit();

    virtual bool initialize(const ModelUnit* unit, int unit_idx, sead::Heap* heap);

    virtual int getType() const = 0;
    virtual sead::SafeString getName() const = 0;

    virtual bool isVisible() const;
    virtual int getMeshNum() const;
    virtual int getSubMeshNum(int mesh_idx) const;
    virtual bool getSubMeshBoundAABB(int mesh_idx, int sub_mesh_idx,
                                     sead::BoundBox3<float>* aabb) const;
    virtual void getBoundSphereImpl(sead::Sphere<sead::Vector3<float>>* sphere) const;

    virtual u32 getPassTextureBit() const;

    virtual bool resetShader(sead::Heap* heap) = 0;
    virtual bool calcViewFrustumCulling(int view_index, int mesh_index, int lod,
                                        const agl::cull::ViewFrustumCulling& culling,
                                        const nn::g3d::ViewVolume& view_volume, float* out);
    virtual void draw(ModelRenderCache* cache, int mesh_index, u32 pass) const = 0;

    void getBoundSphere(sead::Sphere<sead::Vector3<float>>* sphere) const;
    bool isInsideViewFrustum(const agl::cull::ViewFrustumCulling& culling, float* out) const;

    u16 getMaterialIndex() const { return mMaterialIndex; }
    u16 getShapeIndex() const { return mShapeIndex; }
    const ModelUnit* getModelUnit() const { return mModelUnit; }
    u8 getRenderStateBit() const { return mRenderStateBit; }
    void setRenderStateBit(u8 bit) { mRenderStateBit = bit; }

    u32 getPassPriority() const { return mPassPriority; }
    void setPassPriority(u32 priority) { mPassPriority = priority; }

protected:
    /// The unit that owns this render unit.
    const ModelUnit* mModelUnit;  // 0x08
    /// Packed render pass priorities; the high bits hold the main pass priority, the low bits the
    /// secondary one. Used to sort procedural render units in the render queue.
    u32 mPassPriority;    // 0x10
    u16 mShapeIndex;      // 0x14
    u16 mMaterialIndex;   // 0x16
    u8 mRenderStateBit;   // 0x18
    u8 _19[0x20 - 0x19];  // 0x19
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnit, 0x20);

}  // namespace gsys
