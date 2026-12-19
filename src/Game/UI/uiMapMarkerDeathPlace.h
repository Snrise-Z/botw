#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for the place where the player last died.
class MapMarkerDeathPlace : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerDeathPlace, MapMarker)
public:
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
};
KSYS_CHECK_SIZE_NX150(MapMarkerDeathPlace, 0x50);

}  // namespace uking::ui
