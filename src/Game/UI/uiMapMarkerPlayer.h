#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The player's map marker. Not decompiled yet; only the fields needed by other map markers are
/// declared here.
class MapMarkerPlayer : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerPlayer, MapMarker)
public:
    ~MapMarkerPlayer() override;

    s32 mAreaId = -1;      // 0x50
    s32 mPrevAreaId = -1;  // 0x54
};
KSYS_CHECK_SIZE_NX150(MapMarkerPlayer, 0x58);

}  // namespace uking::ui
