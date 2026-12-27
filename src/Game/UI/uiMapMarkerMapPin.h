#pragma once

#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for one of the player's map pins.
class MapMarkerMapPin : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerMapPin, MapMarker)
public:
    MapMarkerMapPin() {
        initDurationTimerSeconds(&mTimerA, 0.0f);
        initDurationTimerSeconds(&mTimerB, 0.0f);
    }

    ~MapMarkerMapPin() override;

    void refreshVisibilityOnFlagChange() override;
    s32 getKind() override;
    void updateFocusInMapRect() override;
    void setFocused(bool focused) override;
    void setVisible(bool visible) override;

    DurationTimer mTimerA{1.0f};  // 0x50
    DurationTimer mTimerB{1.0f};  // 0x68
};
KSYS_CHECK_SIZE_NX150(MapMarkerMapPin, 0x80);

}  // namespace uking::ui
