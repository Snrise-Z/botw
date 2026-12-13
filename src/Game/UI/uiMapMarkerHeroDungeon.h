#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiMapMarkerWithLocation.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker for the dungeon (Divine Beast) the player has activated.
class MapMarkerHeroDungeon : public MapMarkerWithLocation {
    SEAD_RTTI_OVERRIDE(MapMarkerHeroDungeon, MapMarkerWithLocation)
public:
    ~MapMarkerHeroDungeon() override;

    void clearStateFlags() override;
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void applyFlag200State() override;
    void setData(MapMarkerData* data) override;
    void resolveFlagHandles() override;
    void initFlagStates() override;
    void updateFlagStates() override;

    void parseDungeonName();
    bool isDungeonEntered() const;

    sead::SafeString mName;                                          // 0x68
    s32 mDungeonNum = -1;                                            // 0x78
    ksys::gdt::FlagHandle mOpenFlag = ksys::gdt::InvalidHandle;      // 0x7c
    ksys::gdt::FlagHandle mClearFlag = ksys::gdt::InvalidHandle;     // 0x80
    ksys::gdt::FlagHandle mTreasureFlag = ksys::gdt::InvalidHandle;  // 0x84
};
KSYS_CHECK_SIZE_NX150(MapMarkerHeroDungeon, 0x88);

}  // namespace uking::ui
