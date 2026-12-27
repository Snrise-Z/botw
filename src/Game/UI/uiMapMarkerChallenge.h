#pragma once

#include "Game/UI/uiMapMarker.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::qst {
struct IndicatorActor;
}

namespace uking::ui {

/// Marker for one of the challenges that are shown on the map.
class MapMarkerChallenge : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerChallenge, MapMarker)
public:
    ~MapMarkerChallenge() override;

    /// Resolves the handle of the game data flag that controls the marker's visibility.
    virtual void resolveFlagHandle();

    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void updatePos() override;
    void updatePosOnMap() override;
    void applyFlag200State() override;

    /// The quest's actor or location indicator, owned by the corresponding step.
    const ksys::qst::IndicatorActor* mInfo = nullptr;  // 0x50
    /// Handle of the game data flag that controls the marker's visibility.
    ksys::gdt::FlagHandle mFlagHandle = ksys::gdt::InvalidHandle;  // 0x58
};
KSYS_CHECK_SIZE_NX150(MapMarkerChallenge, 0x60);

}  // namespace uking::ui
