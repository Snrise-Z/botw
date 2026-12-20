#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiPauseMenuIconData.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Static data of the pause menu: the layout name, the pouch page tags and the status-icon table.
/// The object lives in the pause menu's translation unit; the remaining fields are not used yet.
struct ScreenPauseMenuData {
    u8 _0[0x150];                                  // 0x000
    sead::SafeString mLayoutName;                  // 0x150
    u8 _160[0x10];                                 // 0x160
    sead::Buffer<s32> mPouchPageTags;              // 0x170
    sead::Buffer<PauseMenuIconData> mStatusIcons;  // 0x180
    u8 _190[0x5f0];                                // 0x190
};
KSYS_CHECK_SIZE_NX150(ScreenPauseMenuData, 0x780);

/// The pause menu's static data. Its contents -- the layout name, the pouch page tags and the
/// status-icon table -- are written by sinit_uiScreenPauseMenu, which is still undecompiled;
/// until its part is implemented the buffers stay empty.
extern ScreenPauseMenuData sScreenPauseMenuData;

}  // namespace uking::ui
