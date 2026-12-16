#include "Game/UI/uiMapMarkerYunBo.h"

#include "Game/UI/uiManager.h"

namespace uking::ui {

void MapMarkerYunBo::updateVisibility() {
    setVisible(mVisible);
}

void MapMarkerYunBo::updateVisibilityOnFlagChange() {
    setVisible(mVisible);
}

void MapMarkerYunBo::updatePos() {
    if (!(mFlags & 0x10))
        return;

    if (mInfoIndex[1] == 1)
        setPos(mInfoPos[1]);
    else if (mInfoIndex[0] == 0)
        setPos(mInfoPos[0]);
}

void MapMarkerYunBo::updatePosOnMap() {
    Manager* manager = Manager::instance();
    const bool menu_open =
        manager->mMenuType - 1 < 4 || (manager->mStateFlags & 0x18) || manager->mMenuState == 1;
    if (!menu_open)
        mIconStopGoState = 0;

    if (mFlags & 0x10) {
        if (mInfoIndex[1] == 1) {
            setPos(mInfoPos[1]);
            mIconStopGoState = mStopGoState[1];
        } else if (mInfoIndex[0] == 0) {
            setPos(mInfoPos[0]);
            mIconStopGoState = mStopGoState[0];
        }
    }

    mInfoIndex[0] = 2;
    mInfoIndex[1] = 2;
}

}  // namespace uking::ui
