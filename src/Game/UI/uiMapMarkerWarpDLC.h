#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for the DLC warp destination.
class MapMarkerWarpDLC : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerWarpDLC, MapMarker)
public:
    void setVisible(bool visible) override;
};
KSYS_CHECK_SIZE_NX150(MapMarkerWarpDLC, 0x50);

}  // namespace uking::ui
