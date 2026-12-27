#pragma once

#include <math/seadVector.h>
#include "Game/UI/uiMapIconEntry.h"

namespace uking::ui {

/// A village's name uses a second widget positioned relative to the village icon.
class MapIconLocationNameEntry : public MapIconEntry {
    SEAD_RTTI_OVERRIDE(MapIconLocationNameEntry, MapIconEntry)
public:
    ~MapIconLocationNameEntry() override;

    void updateInstant() override;
    void updateAnimated() override;
    void updatePosition() override;
    void updateVisibilityInstant() override;
    void attachToParentIfVisible() override;
    void updatePositionAnimated() override;
    void updateVisibilityAnimated() override;
    void attachToParentIfShown() override;

private:
    sead::Vector2f mOffset{0.0f, 0.0f};  // 0x30
};
KSYS_CHECK_SIZE_NX150(MapIconLocationNameEntry, 0x38);

}  // namespace uking::ui
