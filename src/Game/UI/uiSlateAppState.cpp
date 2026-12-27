#include "Game/UI/uiSlateAppState.h"

#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/UI/uiManager.h"
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::ui {

SEAD_SINGLETON_DISPOSER_IMPL(SlateAppState)

SlateAppState::~SlateAppState() = default;

void SlateAppState::reset() {
    mCurrentApp = 1;
    mIsDirty = false;
}

void SlateAppState::resetForReload() {
    mCurrentApp = 1;
    mIsDirty = false;
}

bool SlateAppState::tryResetSelection() {
    if (ScreenEx* screen =
            sead::DynamicCast<ScreenEx>(eui::ScreenMgr::instance()->getScreen(0x2c))) {
        if (screen->isOpened())
            return false;
        if (screen->isOpening())
            return false;
    }

    if (isEventPlaying())
        return false;

    mCurrentApp = 1;
    setPictureBookOpenMode(0);
    setAlbumOpenMode(0, -1, sAlbumOpenName);
    mSelectedIndex = 0;
    return true;
}

bool SlateAppState::isAppModeAvailable(s32 mode) const {
    if (mode == mRequestedApp)
        return true;

    switch (mode) {
    case 0:
        for (s32 rune = 0; rune < 8; ++rune) {
            if (checkIsGetRune(rune))
                return true;
        }
        break;
    case 1:
        return true;
    case 2:
        return ksys::gdt::getFlag_IsGet_Obj_Album();
    case 3:
        return ksys::gdt::getFlag_IsGet_Obj_PictureBook();
    }
    return false;
}

}  // namespace uking::ui
