#include "Game/UI/uiMapMarkerMapName.h"

#include "Game/UI/uiMapAppDataMgr.h"

namespace uking::ui {

// NON_MATCHING: the base destructor loads both default positions through the GOT and
// pairs the component stores differently when clearing the two location pointers.
MapMarkerMapName::~MapMarkerMapName() {
    mLocationInfo = nullptr;
    mLocationPointer = nullptr;
}

// NON_MATCHING: the tower mask uses an explicit low-five-bit shift count. The branch on
// the view test is scheduled differently relative to loading the visibility callback.
void MapMarkerMapName::updateVisibility() {
    if (mMapAreaNum == 0xff ||
        (MapAppDataMgr::instance()->mTowerMask & (1u << (u32(mMapAreaNum) & 0x1f)))) {
        if (isShownInCurrentView()) {
            setVisible(true);
            return;
        }
    }
    setVisible(false);
}

// NON_MATCHING: the inlined tower test masks the shift count explicitly, and the branch
// on the view test moves relative to the callback load.
void MapMarkerMapName::updateVisibilityOnFlagChange() {
    MapMarkerMapName::updateVisibility();
}

}  // namespace uking::ui
