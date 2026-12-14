#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A map marker for the player's horse. It is shown while an active horse exists and hidden
/// while the player is riding the horse.
class MapMarkerHorse : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerHorse, MapMarker)
public:
    s32 getKind() override;
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void updatePos() override;
    void updatePosOnMap() override;
    void updateFocusInMapRadius() override;

    /// Whether an active horse exists (or the player is riding one).
    bool mIsHorseActive = false;  // 0x50
};
KSYS_CHECK_SIZE_NX150(MapMarkerHorse, 0x58);

}  // namespace uking::ui
