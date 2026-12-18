#pragma once

#include <prim/seadRuntimeTypeInfo.h>

namespace eui {
class LayoutEx;
}

namespace uking::ui {

class MapMarker;

/// An icon displayed on the map app. Not decompiled yet; only the fields and the function used by
/// map markers are declared here.
class MapIconEntry {
    SEAD_RTTI_BASE(MapIconEntry)
public:
    virtual ~MapIconEntry();

    /// Removes the entry's pane from its parent pane.
    void detachFromParent();

    eui::LayoutEx* mLayout;      // 0x08
    MapMarker* mAttachedMarker;  // 0x10
    MapMarker* mOwnerMarker;     // 0x18
    void* mPane;                 // 0x20
};

}  // namespace uking::ui
