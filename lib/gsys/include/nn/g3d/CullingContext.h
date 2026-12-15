#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// The scratch area that ShapeObj::TestSubMeshIntersection fills in with the sub mesh range it
/// found.
struct CullingContext {
    u32 mFlags = 0;         // 0x00
    s32 mLod = -1;          // 0x04
    u32 mSubMeshIndex = 0;  // 0x08
    u32 mSubMeshCount = 0;  // 0x0c
    u32 _10 = 0;            // 0x10
};
KSYS_CHECK_SIZE_NX150(CullingContext, 0x14);

}  // namespace nn::g3d
