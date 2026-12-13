#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiMapMarkerWithLocation.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class MapMarkerRemains : public MapMarkerWithLocation {
    SEAD_RTTI_OVERRIDE(MapMarkerRemains, MapMarkerWithLocation)
public:
    ~MapMarkerRemains() override;

    void clearStateFlags() override;
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void updatePos() override;
    void updatePosOnMap() override;
    void applyFlag200State() override;
    void setData(MapMarkerData* data) override;
    void resolveFlagHandles() override;
    void initFlagStates() override;
    void updateFlagStates() override;

    void parseLocationName();
    const char* getWarpStageName() const;
    const char* getWarpStartPosName() const;

    ksys::act::BaseProcLink mProcLink;                            // 0x68
    sead::SafeString mName;                                       // 0x78
    ksys::gdt::FlagHandle mEnterFlag = ksys::gdt::InvalidHandle;  // 0x88
    ksys::gdt::FlagHandle mClearFlag = ksys::gdt::InvalidHandle;  // 0x8c
    bool mVisibleWhenCleared = false;                             // 0x90
    bool mUseWarpNamesFromData = true;                            // 0x91
};
KSYS_CHECK_SIZE_NX150(MapMarkerRemains, 0x98);

}  // namespace uking::ui
