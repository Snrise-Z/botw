#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for one of the player's map stamps.
class MapMarkerMapStamp : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerMapStamp, MapMarker)
public:
    s32 getKind() override;
    void updateFocusInMapRect() override;
    void setFocused(bool focused) override;
    void setVisible(bool visible) override;
};
KSYS_CHECK_SIZE_NX150(MapMarkerMapStamp, 0x50);

}  // namespace uking::ui
