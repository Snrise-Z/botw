#include "Game/UI/uiMapMarkerDeathPlace.h"

#include "Game/GameOverPosMgr.h"

namespace uking::ui {

void MapMarkerDeathPlace::updateVisibility() {
    if (GameOverPosMgr::instance()->getGameOverPosCount() > mIndex) {
        setVisible(true);
        setPos(GameOverPosMgr::instance()->getGameOverPosition());
    } else {
        setVisible(false);
    }
}

void MapMarkerDeathPlace::updateVisibilityOnFlagChange() {
    MapMarkerDeathPlace::updateVisibility();
}

}  // namespace uking::ui
