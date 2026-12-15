#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/ShapeObj.h"

namespace nn::g3d {

/// One sub mesh of a mesh resource. Only the fields used by gsys are declared.
struct ResMesh {
    u8 _00[0x34];
    /// The number of sub meshes the mesh contains.
    u16 mSubMeshCount;  // 0x34
    u8 _36[0x2];        // 0x36
};
KSYS_CHECK_SIZE_NX150(ResMesh, 0x38);

}  // namespace nn::g3d
