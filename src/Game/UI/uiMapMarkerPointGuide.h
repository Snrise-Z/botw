#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/GameData/gdtFlag.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class MapMarkerPointGuide : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerPointGuide, MapMarker)
public:
    virtual void resolveFlagHandles();

    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;

    ksys::gdt::FlagHandle mVisibleFlag = ksys::gdt::InvalidHandle;          // 0x50
    ksys::gdt::FlagType mVisibleFlagType = ksys::gdt::FlagType::Invalid;    // 0x54
    ksys::gdt::FlagHandle mInvisibleFlag = ksys::gdt::InvalidHandle;        // 0x58
    ksys::gdt::FlagType mInvisibleFlagType = ksys::gdt::FlagType::Invalid;  // 0x5c
};
KSYS_CHECK_SIZE_NX150(MapMarkerPointGuide, 0x60);

}  // namespace uking::ui
