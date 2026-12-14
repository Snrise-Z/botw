#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

class ModelViewData;

/// One entry of the queue produced by ModelUnit::calcCulling_.
class ModelQueueResult {
public:
    f32 mMinDepth;         // 0x00
    f32 mMaxDepth;         // 0x04
    u32 mRenderFlags;      // 0x08
    u32 mCullingFlags;     // 0x0c
    u32 mOcclusionFlags;   // 0x10
    u32 mLodLevel;         // 0x14
    u32 mSortFlags;        // 0x18
    u32 _1c;               // 0x1c
    ModelViewData* mUnit;  // 0x20
    u8 mHasDrawObj;        // 0x28
    u8 _29[0x30 - 0x29];   // 0x29
};
KSYS_CHECK_SIZE_NX150(ModelQueueResult, 0x30);

}  // namespace gsys
