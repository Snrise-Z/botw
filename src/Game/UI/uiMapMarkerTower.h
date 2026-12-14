#pragma once

#include "Game/UI/uiMapMarkerWithLocation.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for a Sheikah tower. The marker's game data flag is derived from the map area it
/// belongs to.
class MapMarkerTower : public MapMarkerWithLocation {
    SEAD_RTTI_OVERRIDE(MapMarkerTower, MapMarkerWithLocation)
public:
    ~MapMarkerTower() override;

    void setData(MapMarkerData* data) override;
    void resolveFlagHandles() override;
    void clearStateFlags() override;
    void initFlagStates() override;
    void updateFlagStates() override;
    void applyFlag200State() override;

    /// The flag 200 state of the tower, applied when the marker is focused.
    bool mFlag200State = false;                                    // 0x64
    ksys::gdt::FlagHandle mFlagHandle = ksys::gdt::InvalidHandle;  // 0x68
};
KSYS_CHECK_SIZE_NX150(MapMarkerTower, 0x70);

}  // namespace uking::ui
