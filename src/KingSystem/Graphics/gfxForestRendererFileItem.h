#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

// One item of a .blwp container loaded by PlacementMapMgr::initForestRendererFiles.
struct ForestRendererFileItem {
    sead::Vector3f pos_a;  // 0x00
    sead::Vector3f pos_b;  // 0x0c
    f32 distance;          // 0x18
    u32 _1c;               // 0x1c
};
KSYS_CHECK_SIZE_NX150(ForestRendererFileItem, 0x20);

}  // namespace ksys::gfx
