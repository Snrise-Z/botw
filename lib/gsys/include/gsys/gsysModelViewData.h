#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelViewInfo.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

class ModelRenderUnitSortNode;

/// Per-view data used to calculate level of detail and to sort a model unit's render units.
class ModelViewData {
public:
    ModelRenderUnitSortNode* mSortNodes;  // 0x00
    f32 mLodDistance0;                    // 0x08
    f32 mLodDistance1;                    // 0x0c
    f32 mLodScale;                        // 0x10
    f32 mLodA;                            // 0x14
    f32 mLodB;                            // 0x18
    f32 mLodC;                            // 0x1c
    void* mWorkData0;                     // 0x20
    void* mWorkData1;                     // 0x28
    u32 mWorkFlags;                       // 0x30
    u32 _34;                              // 0x34
    ModelViewInfo mViewInfo;              // 0x38
};
KSYS_CHECK_SIZE_NX150(ModelViewData, 0x58);

}  // namespace gsys
