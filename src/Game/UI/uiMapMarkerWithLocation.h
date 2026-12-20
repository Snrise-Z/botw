#pragma once

#include "Game/UI/uiMapMarker.h"
#include "Game/UI/uiMapMarkerData.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class MapMarkerWithLocation : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerWithLocation, MapMarker)
public:
    ~MapMarkerWithLocation() override;

    void resetState() override;
    void refreshVisibilityOnFlagChange() override;
    void clearStateFlags() override;
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void calcVisible() override;
    void detachIconEntry() override;
    void updateNameText() override;

    virtual void setData(MapMarkerData* data);
    virtual void resolveFlagHandles();
    virtual void initFlagStates();
    virtual void updateFlagStates();

    void setIconEntry(MapIconEntry* entry);

    MapIconEntry* mLocationIconEntry = nullptr;  // 0x50
    MapMarkerData* mData = nullptr;              // 0x58
    s32 mAreaVisibility = 0;                     // 0x60
};
KSYS_CHECK_SIZE_NX150(MapMarkerWithLocation, 0x68);

// Defined inline here so that the destructors of the derived classes can inline it, like in the
// original.
// NON_MATCHING: same resets as the original, with the inlined base destructor scheduled
// differently.
inline MapMarkerWithLocation::~MapMarkerWithLocation() {
    mLocationIconEntry = nullptr;
    mData = nullptr;
    mAreaVisibility = 0;
}

}  // namespace uking::ui
