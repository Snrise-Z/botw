#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::as {

/// Buffer holding the pose of a set of bones. Owned by ASList.
/// Only the layout is needed here; the methods are decompiled separately.
class PoseBuffer {
public:
    virtual ~PoseBuffer();

private:
    s32 mCount = 0;           // 0x08
    u32 _0c = 0;              // 0x0c
    void* mBuffer = nullptr;  // 0x10
    void* _18 = nullptr;      // 0x18
    s16 _20 = 0;              // 0x20
    u8 _22[6] = {};
};
KSYS_CHECK_SIZE_NX150(PoseBuffer, 0x28);

}  // namespace ksys::as
