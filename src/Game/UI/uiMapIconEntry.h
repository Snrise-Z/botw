#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class LayoutEx;
class MassDrawPane;
}  // namespace eui

namespace nn::ui2d {
class Pane;
}

namespace uking::ui {

class MapMarker;

/// A map icon widget. Entries are reused when their markers go out of focus.
class MapIconEntry {
    SEAD_RTTI_BASE(MapIconEntry)
public:
    virtual ~MapIconEntry();

    virtual void updateInstant();
    virtual void updateAnimated();
    virtual void setLayout(eui::LayoutEx* layout);
    virtual void updatePosition();
    virtual void updateVisibilityInstant();
    virtual void attachToParentIfVisible();
    virtual void updatePositionAnimated();
    virtual void updateVisibilityAnimated();
    virtual void releaseFinishedMarker();
    virtual void attachToParentIfShown();
    virtual s32 getIconVariant();

    /// Removes the entry's pane from its parent pane.
    void detachFromParent();

    eui::LayoutEx* mLayout = nullptr;            // 0x08
    eui::MassDrawPane* mMassDrawPane = nullptr;  // 0x10
    MapMarker* mOwnerMarker = nullptr;           // 0x18
    nn::ui2d::Pane* mParentPane = nullptr;       // 0x20
    u32 mIconType = 0x21;                        // 0x28
    bool mInstanceVisible = false;               // 0x2c
};
KSYS_CHECK_SIZE_NX150(MapIconEntry, 0x30);

}  // namespace uking::ui
