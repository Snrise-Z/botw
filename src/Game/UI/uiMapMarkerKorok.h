#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class KorokLocation;

/// Marker for a Korok location. The Korok locations are stored by the UI manager.
class MapMarkerKorok : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerKorok, MapMarker)
public:
    ~MapMarkerKorok() override;

    /// Resolves the handle of the game data flag that records whether the Korok was found.
    virtual void resolveFlagHandle();
    virtual void calcVisibleWithFlag8();

    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void calcVisible() override;
    void updateFocus() override;
    void updateFocusOnMap() override;
    void updateNameText() override;

    /// The Korok location the marker shows.
    KorokLocation* mKorokLocation = nullptr;  // 0x50
};
KSYS_CHECK_SIZE_NX150(MapMarkerKorok, 0x58);

}  // namespace uking::ui
