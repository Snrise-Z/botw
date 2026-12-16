#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderUnit.h"

namespace gsys {

/// One entry of a gsys::ModelRenderQueue; holds the render unit to draw and the keys it is
/// sorted by.
class ModelRenderUnitSortNode {
public:
    /// Bit 7 of mRenderStateBit marks an entry as drawn.
    enum RenderStateFlag {
        RenderStateFlag_Drawn = 1 << 7,
    };

    ModelRenderUnitSortNode();
    ~ModelRenderUnitSortNode();

    ModelRenderUnit* mUnit;  // 0x00
    u32 mFlags;              // 0x08
    /// The render state bit the unit is drawn with; bit 7 marks the entry as drawn.
    u8 mRenderStateBit;  // 0x0c
    /// The packed sub mesh the entry was queued for: bits 2-3 hold the shader variation and
    /// bits 4-6 the sub mesh index.
    u8 mSubMeshIndex;  // 0x0d
    /// The Xlu Z pre-pass slot the entry belongs to, or 0xffff if it is not drawn in one.
    u16 mXluZPrePassIndex;  // 0x0e
    u32 mPriority;          // 0x10
    f32 mDepth;             // 0x14
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitSortNode, 0x18);

}  // namespace gsys
