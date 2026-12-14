#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderUnit.h"

namespace gsys {

/// One entry of a gsys::ModelRenderQueue; holds the render unit to draw and the keys it is
/// sorted by.
class ModelRenderUnitSortNode {
public:
    ModelRenderUnitSortNode();
    ~ModelRenderUnitSortNode();

    ModelRenderUnit* mUnit;  // 0x00
    u32 mFlags;              // 0x08
    u16 mSubMeshIndex;       // 0x0c
    u16 mXluZPrePassIndex;   // 0x0e
    u32 mPriority;           // 0x10
    f32 mDepth;              // 0x14
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitSortNode, 0x18);

}  // namespace gsys
