#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiMapMarkerWithLocation.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for a location the player can start from (e.g. shrines or towers).
class MapMarkerStartPoint : public MapMarkerWithLocation {
    SEAD_RTTI_OVERRIDE(MapMarkerStartPoint, MapMarkerWithLocation)
public:
    ~MapMarkerStartPoint() override;

    void setData(MapMarkerData* data) override;
    void resolveFlagHandles() override;
    void clearStateFlags() override;
    void initFlagStates() override;
    void updateFlagStates() override;
    void applyFlag200State() override;

    void parseLocationName();

    sead::SafeString mName;                                        // 0x68
    ksys::gdt::FlagHandle mFlagHandle = ksys::gdt::InvalidHandle;  // 0x78
};
KSYS_CHECK_SIZE_NX150(MapMarkerStartPoint, 0x80);

}  // namespace uking::ui
