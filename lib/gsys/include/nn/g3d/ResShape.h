#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {
class G3dResShapeEx;
}

namespace nn::g3d {

class ResMesh;

/// Partial model of a g3d shape resource's data block. Only the fields used by gsys are declared.
struct ResShape {
    u8 _00[0x20];
    /// The meshes the shape contains.
    ResMesh* mMeshes;  // 0x20
    u8 _28[0x28];
    /// The gsys extension attached to this shape.
    gsys::G3dResShapeEx* mEx;  // 0x50
    u8 _58[0x6];
    u16 mMaterialIndex;  // 0x5e
    u16 mShapeIndex;     // 0x60
    u8 _62[0x5];
    /// The number of meshes the shape contains.
    u8 mMeshCount;  // 0x67
    u8 _68[0x8];
};
KSYS_CHECK_SIZE_NX150(ResShape, 0x70);

}  // namespace nn::g3d
