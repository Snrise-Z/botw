#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The icon path and localized name/description of a rune app entry.
struct RuneAppDisplayInfo {
    bool _0 = false;                       // 0x00
    sead::FixedSafeString<128> mIconPath;  // 0x08
    eui::MessageString mName;              // 0xa0
    eui::MessageString mDescription;       // 0xb0
};
KSYS_CHECK_SIZE_NX150(RuneAppDisplayInfo, 0xc0);

}  // namespace uking::ui
