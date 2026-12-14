#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Per-view information used when calculating a model unit's level of detail.
class ModelViewInfo {
public:
    ModelViewInfo();
    ~ModelViewInfo();

    s32 mLevel;  // 0x00
    u8 _04[0x08 - 0x04];
    void* mData;  // 0x08 (points at the inline storage below by default)
    u8 mFlag0;    // 0x10
    u8 mFlag1;    // 0x11
    u8 _12[0x14 - 0x12];
    f32 mValue;   // 0x14
    u32 mValue2;  // 0x18
    u32 _1c;      // 0x1c
};
KSYS_CHECK_SIZE_NX150(ModelViewInfo, 0x20);

}  // namespace gsys
