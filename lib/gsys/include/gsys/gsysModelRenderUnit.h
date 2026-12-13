#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
template <typename T>
struct BoundBox3;
template <typename T>
struct Sphere;
template <typename T>
struct Vector3;
}  // namespace sead

namespace gsys {

class ModelUnit;

/// One renderable unit of a model.
class ModelRenderUnit {
public:
    virtual ~ModelRenderUnit();

    virtual void initialize(const ModelUnit* unit, int unit_idx, sead::Heap* heap);

    virtual int getType() const = 0;
    virtual sead::SafeString getName() const = 0;

    virtual bool isVisible() const;
    virtual int getMeshNum() const;
    virtual int getSubMeshNum(int mesh_idx) const;
    virtual bool getSubMeshBoundAABB(int mesh_idx, int sub_mesh_idx,
                                     sead::BoundBox3<float>* aabb) const;
    virtual bool getBoundSphereImpl(sead::Sphere<sead::Vector3<float>>* sphere) const;

    virtual u32 getPassTextureBit() const;
};

}  // namespace gsys
