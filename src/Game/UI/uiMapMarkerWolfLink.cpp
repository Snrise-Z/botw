#include "Game/UI/uiMapMarkerWolfLink.h"

#include "Game/Actor/System/actWolfLinkMgr.h"

namespace uking::ui {

void MapMarkerWolfLink::updateVisibility() {
    auto* mgr = WolfLinkMgr::instance();
    setVisible(mgr && mgr->isActive());
}

void MapMarkerWolfLink::updateVisibilityOnFlagChange() {
    MapMarkerWolfLink::updateVisibility();
}

}  // namespace uking::ui
