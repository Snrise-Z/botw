#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelViewInfo.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

class ModelRenderUnitSortNode;

/// Per-view data used to calculate level of detail and to sort a model unit's render units.
class ModelViewLodData {
public:
    ModelRenderUnitSortNode* mSortNodes;  // 0x00
    ModelViewInfo::Lod mLod;              // 0x08
    void* mWorkData0;                     // 0x20
    void* mWorkData1;                     // 0x28
    u32 mWorkFlags;                       // 0x30
    u32 _34;                              // 0x34
    ModelViewInfo mViewInfo;              // 0x38
};
KSYS_CHECK_SIZE_NX150(ModelViewLodData, 0x58);

}  // namespace gsys
