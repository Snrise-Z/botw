#pragma once

#include "Game/UI/uiLocationInfo.h"
#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class LocationPointer;

/// Marker that shows the name of a location on the map. Each marker is backed either by an entry
/// of the location list or by an entry of the location pointer list.
class MapMarkerMapName : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerMapName, MapMarker)
public:
    ~MapMarkerMapName() override;

    /// Resolves the handle of the game data flag of the location pointer.
    virtual void resolveFlagHandle();

    /// Whether the location the marker shows is part of the current view.
    bool isShownInCurrentView() const;

    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void updateFocus() override;
    void updateFocusOnMap() override;
    void updateNameText() override;

    /// The location the marker shows, or null if the marker is backed by a location pointer.
    LocationInfo* mLocationInfo = nullptr;  // 0x50
    /// The location pointer the marker shows, or null if it is backed by a location.
    LocationPointer* mLocationPointer = nullptr;  // 0x58
};
KSYS_CHECK_SIZE_NX150(MapMarkerMapName, 0x60);

}  // namespace uking::ui
