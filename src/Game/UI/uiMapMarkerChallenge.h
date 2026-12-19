#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for one of the challenges that are shown on the map.
class MapMarkerChallenge : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerChallenge, MapMarker)
public:
    /// Resolves the handle of the game data flag that controls the marker's visibility.
    void resolveFlagHandle();

    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void updatePos() override;
    void updatePosOnMap() override;
    void applyFlag200State() override;

    /// The challenge data the marker refers to; not modelled yet.
    const void* mInfo = nullptr;  // 0x50
    /// Handle of the game data flag that controls the marker's visibility.
    ksys::gdt::FlagHandle mFlagHandle = ksys::gdt::InvalidHandle;  // 0x58
};
KSYS_CHECK_SIZE_NX150(MapMarkerChallenge, 0x60);

}  // namespace uking::ui
