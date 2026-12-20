#include "Game/UI/uiSlateAppState.h"

#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/UI/uiManager.h"
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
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

}  // namespace uking::ui
