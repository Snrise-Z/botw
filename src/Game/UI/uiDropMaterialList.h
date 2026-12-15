#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Describes the drop materials collected for a picture book entry: the material names and how
/// many were collected. Filled in by collectDropMaterials.
struct DropMaterialList {
    sead::SafeArray<sead::FixedSafeString<64>, 15> names;  // 0x000
    s32 count;                                             // 0x528
};
KSYS_CHECK_SIZE_NX150(DropMaterialList, 0x530);

}  // namespace uking::ui
