#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// A resource handle for one cell of the divided TeraMesh rigid body grid.
struct TeraMeshRigidBodyHandle {
    res::Handle mHandle;  // 0x00
    s32 mGridX = -1;      // 0x50
    s32 mGridY = -1;      // 0x54
};
KSYS_CHECK_SIZE_NX150(TeraMeshRigidBodyHandle, 0x58);

}  // namespace ksys::phys
