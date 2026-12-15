#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class CullingContext;
class ResShape;
class ViewVolume;

/// A bound sphere as it is stored in a shape object. The center is padded to sixteen bytes, so the
/// radius follows at 0x10.
struct ShapeBoundSphere {
    sead::Vector3f mCenter;  // 0x00
    f32 _0c;                 // 0x0c
    f32 mRadius;             // 0x10
};
KSYS_CHECK_SIZE_NX150(ShapeBoundSphere, 0x14);

/// The bound box of one sub mesh. `mMin` and `mMax` are padded to sixteen bytes.
struct SubMeshBoundAabb {
    sead::Vector3f mMin;  // 0x00
    f32 _0c;              // 0x0c
    sead::Vector3f mMax;  // 0x10
    f32 _1c;              // 0x1c
};
KSYS_CHECK_SIZE_NX150(SubMeshBoundAabb, 0x20);

/// The runtime shape object of a g3d model. The SDK does not provide the class definition yet, so
/// the layout is reconstructed from the functions that use it.
class ShapeObj {
public:
    /// Tests which of the shape's sub meshes intersect the given view volume.
    bool TestSubMeshIntersection(CullingContext* context, const ViewVolume& view_volume,
                                 int lod) const;

    ResShape* mResShape;             // 0x00
    u32 mFlags;                      // 0x08
    u8 _0c;                          // 0x0c
    bool mSplitBlockBuffer;          // 0x0d
    u8 mNumShape;                    // 0x0e
    u8 mNumSubMesh;                  // 0x0f
    u8 _10[0x10];                    // 0x10
    void* mBlockBuffer;              // 0x20
    u8 _28[0x10];                    // 0x28
    ShapeBoundSphere* mBoundSphere;  // 0x38
    SubMeshBoundAabb* mBoundAabbs;   // 0x40
    u8 _48[0x18];                    // 0x48
    u8 _60[0x8];                     // 0x60
};
KSYS_CHECK_SIZE_NX150(ShapeObj, 0x68);

}  // namespace nn::g3d
