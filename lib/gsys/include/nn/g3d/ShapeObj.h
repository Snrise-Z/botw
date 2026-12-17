#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/ResShape.h"
#include "nn/g3d/Sphere.h"

namespace nn::g3d {

class SkeletonObj;

/// Partial model of a g3d shape object. Only the bounding data that gsys calculates is declared;
/// the shape stores a pair of bounding spheres for every lod level.
class ShapeObj {
public:
    /// Calculates the bounding spheres of the shape for \a lod.
    void CalculateBounding(const SkeletonObj* skeleton, s32 lod);
    /// Calculates the bounding volume of the mesh at \a mesh_index.
    void CalculateSubMeshBounding(const SkeletonObj* skeleton, s32 mesh_index);

    const ResShape* GetResShape() const { return m_ResShape; }
    /// The number of meshes of the shape.
    s32 GetMeshNum() const { return m_ResShape->mMeshCount; }
    /// The bounding sphere of the shape for \a lod.
    const Sphere* GetBoundSphere(s32 lod) const { return &m_BoundSpheres[lod * 2]; }

private:
    const ResShape* m_ResShape;  // 0x00
    u8 _08[0x30];                // 0x08
    Sphere* m_BoundSpheres;      // 0x38
    u8 _40[0x28];                // 0x40
};
KSYS_CHECK_SIZE_NX150(ShapeObj, 0x68);

}  // namespace nn::g3d
