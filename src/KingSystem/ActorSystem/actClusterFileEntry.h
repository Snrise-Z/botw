#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actClusterFileInstance.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// One entry of a cluster resource: the instances that use one model.
struct ClusterFileEntry {
    u32 mSize;                         // 0x00
    u32 mCount;                        // 0x04
    s32 mNameOffset;                   // 0x08
    u32 _0c;                           // 0x0c
    ClusterFileInstance mInstances[];  // 0x10
};
KSYS_CHECK_SIZE_NX150(ClusterFileEntry, 0x10);

}  // namespace ksys::act
