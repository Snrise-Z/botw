#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// The per-unit data that ties a model unit to the render options manager.
class ModelRenderData {
public:
    /// Per-manager data attached to this unit. The meaning is not decompiled yet; the managers
    /// store their own bookkeeping here.
    void* mUserData0;  // 0x00
    void* mUserData1;  // 0x08
    void* mUserData2;  // 0x10
    void* mUserData3;  // 0x18
    /// Index of the MassRenderer instance data for this unit; bit 31 marks the index as inactive.
    s32 mRenderIndex;  // 0x20
    u32 _24;           // 0x24
    u32 mIndexCount;   // 0x28
    u32 _2c;           // 0x2c
    u32* mIndices;     // 0x30
    u8* mIndexData;    // 0x38
    u32 mFlags;        // 0x40
    u32 _44;           // 0x44
};
KSYS_CHECK_SIZE_NX150(ModelRenderData, 0x48);

}  // namespace gsys
