#include "Game/UI/uiMapMarkerKorok.h"

#include "Game/UI/uiKorokLocation.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::ui {

// NON_MATCHING: the base destructor copies both default positions component by component
// through the GOT instead of using the map's shared static data and paired stores.
MapMarkerKorok::~MapMarkerKorok() {
    mKorokLocation = nullptr;
}

void MapMarkerKorok::resolveFlagHandle() {
    auto* location = mKorokLocation;
    if (location && location->mFlagName && location->mFlagName[0] != '\0')
        location->mFlagHandle = ksys::gdt::Manager::instance()->getBoolHandle(location->mFlagName);
}

void MapMarkerKorok::updateVisibility() {
    if (!MapAppDataMgr::instance()->mMapScrollEnabled) {
        mFlags &= ~0x80u;
    } else if (mKorokLocation && mKorokLocation->mFlagHandle != ksys::gdt::InvalidHandle) {
        const bool found = ksys::gdt::getFlagGenericBool(mKorokLocation->mFlagHandle);
        mFlags = found ? (mFlags | 0x80) : (mFlags & ~0x80u);
    }
}

void MapMarkerKorok::updateVisibilityOnFlagChange() {
    MapMarkerKorok::updateVisibility();
}

}  // namespace uking::ui
