#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiMapMarkerWithLocation.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for a laboratory (e.g. the Hateno Ancient Tech Lab).
class MapMarkerLabo : public MapMarkerWithLocation {
    SEAD_RTTI_OVERRIDE(MapMarkerLabo, MapMarkerWithLocation)
public:
    ~MapMarkerLabo() override;

    void setData(MapMarkerData* data) override;
    void resolveFlagHandles() override;
    void clearStateFlags() override;
    void initFlagStates() override;
    void updateFlagStates() override;
    void applyFlag200State() override;

    void parseLocationName();

    sead::SafeString mName;                                        // 0x68
    ksys::gdt::FlagHandle mFlagHandle = ksys::gdt::InvalidHandle;  // 0x78
};
KSYS_CHECK_SIZE_NX150(MapMarkerLabo, 0x80);

}  // namespace uking::ui
