#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The player's map marker. Its current and previous tower areas are also used by Guardian markers.
class MapMarkerPlayer : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerPlayer, MapMarker)
public:
    ~MapMarkerPlayer() override;

    void resetState() override;
    void refreshVisibilityOnFlagChange() override;
    void refreshPos() override;
    void refreshPosOnMap() override;
    void updateVisibility() override;
    void updatePos() override;
    void updatePosOnMap() override;
    void updateScreenPos() override;
    void applyFlag200State() override;
    void setPos(const sead::Vector3f& pos) override;

    s32 mAreaId = -1;      // 0x50
    s32 mPrevAreaId = -1;  // 0x54
};
KSYS_CHECK_SIZE_NX150(MapMarkerPlayer, 0x58);

}  // namespace uking::ui
