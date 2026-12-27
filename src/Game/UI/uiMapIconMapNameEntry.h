#pragma once

#include "Game/UI/uiMapIconEntry.h"

namespace eui {
class Animator;
}

namespace uking::ui {

/// A map label for a location or a location pointer.
class MapIconMapNameEntry : public MapIconEntry {
    SEAD_RTTI_OVERRIDE(MapIconMapNameEntry, MapIconEntry)
public:
    ~MapIconMapNameEntry() override;

    void updateVisibilityInstant() override;
    void updateVisibilityAnimated() override;

    void updateScaleForZoom();

    eui::Animator* mTypeAnim = nullptr;  // 0x30
};
KSYS_CHECK_SIZE_NX150(MapIconMapNameEntry, 0x38);

void setMapMarkerAncientText(MapIconMapNameEntry* entry);

}  // namespace uking::ui
