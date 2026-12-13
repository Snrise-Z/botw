#pragma once

#include <math/seadVector.h>
#include "Game/UI/uiMapMarker.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::map {
class Object;
}

namespace uking::ui {

/// A map marker that tracks a Guardian actor and controls its visibility based on the tower area
/// the player is in.
class MapMarkerGuardian : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerGuardian, MapMarker)
public:
    ~MapMarkerGuardian() override;

    void resetState() override;
    void refreshVisibilityOnFlagChange() override;
    void refreshPos() override;
    void refreshPosOnMap() override;
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void updatePos() override;
    void updatePosOnMap() override;
    void updateFocusOnMap() override;
    void applyFlag200State() override;
    void setFocused(bool focused) override;
    void setVisible(bool visible) override;
    void setVisibleFlag(bool visible) override;
    void setFocusedFlag(bool focused) override;

    /// Updates the actor link and records whether the Guardian actor is linked.
    void refreshActorLink();

    /// @return 1 if the marker was added to the tracked icon list, -1 if it was removed,
    ///         0 otherwise.
    s32 updateVisibilityByTowerArea();

    /// @return 0 if the marker is still visible, -1 if it was removed from the tracked list.
    s32 updateOnMap();

    /// Like setVisible(), but also reports whether the tracked icon list changed.
    s32 setVisibleAndTrack(bool visible);

    /// @return whether the Guardian's state is one of the tracked states.
    bool isGuardianStateSet() const;

    /// Updates the tracked Guardian state from the linked actor.
    void updateActorState();

    ksys::map::Object* mObject = nullptr;  // 0x50
    s32 mAreaId = -1;                      // 0x58
    ksys::act::BaseProcLink mLink;         // 0x60
    bool mHasActor = false;                // 0x70
    bool mPrevHasActor = false;            // 0x71
    sead::Vector3f mWorldPos;              // 0x74
    s32 mGuardianState = 0;                // 0x80
    s32 mPrevGuardianState = 0;            // 0x84
};
KSYS_CHECK_SIZE_NX150(MapMarkerGuardian, 0x88);

}  // namespace uking::ui
