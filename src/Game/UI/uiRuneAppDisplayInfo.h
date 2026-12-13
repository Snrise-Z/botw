#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The text and icon used to display a Sheikah Slate rune or app in the pause menu.
struct RuneAppDisplayInfo {
    bool mIsUnlocked = false;              // 0x00
    sead::FixedSafeString<128> mIconPath;  // 0x08
    eui::MessageString mName;              // 0xa0
    eui::MessageString mDescription;       // 0xb0
};
KSYS_CHECK_SIZE_NX150(RuneAppDisplayInfo, 0xc0);

/// Fills @a info with the display information for the rune in the app slot @a slot.
/// @a variant selects between different layouts of the same slot; -1 picks the default one.
void getRuneAppDisplayInfoBySlot(s32 slot, RuneAppDisplayInfo* info, s32 variant);

}  // namespace uking::ui
