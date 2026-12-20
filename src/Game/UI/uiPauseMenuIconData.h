#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// An entry of the pause menu's status-icon table.
struct PauseMenuIconData {
    s32 mIndex;              // 0x00
    sead::SafeString mName;  // 0x08
};
KSYS_CHECK_SIZE_NX150(PauseMenuIconData, 0x18);

}  // namespace uking::ui
