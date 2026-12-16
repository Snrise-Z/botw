#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// An actor name and the Divine Beast it belongs to; used to order the hero soul icons.
struct HeroSoulInfo {
    s32 mType;               // 0x00
    sead::SafeString mName;  // 0x08
};
KSYS_CHECK_SIZE_NX150(HeroSoulInfo, 0x18);

}  // namespace uking::ui
