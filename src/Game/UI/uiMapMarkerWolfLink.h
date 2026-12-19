#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker that shows Wolf Link's position on the map.
class MapMarkerWolfLink : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerWolfLink, MapMarker)
public:
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void updatePos() override;
    void updatePosOnMap() override;
};
KSYS_CHECK_SIZE_NX150(MapMarkerWolfLink, 0x50);

}  // namespace uking::ui
