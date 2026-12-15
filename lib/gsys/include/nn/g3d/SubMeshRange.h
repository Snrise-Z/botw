#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// A contiguous range of sub meshes of one mesh.
class SubMeshRange {
public:
    u16 mSubMeshIndex;  // 0x00
    u16 mSubMeshCount;  // 0x02
    u16 mLod;           // 0x04
};
KSYS_CHECK_SIZE_NX150(SubMeshRange, 0x6);

}  // namespace nn::g3d
