#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include "Game/UI/uiMapMarker.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Marker that shows Yunobo's position on the map during the Divine Beast Vah Rudania quest.
///
/// The AI gives the marker up to two "info" entries (a position and the stop/go icon state); the
/// marker picks one of them when the map is updated.
class MapMarkerYunBo : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerYunBo, MapMarker)
public:
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void updatePos() override;
    void updatePosOnMap() override;

    /// Whether the marker should be shown.
    bool mVisible = false;  // 0x50

    /// The index of the info written to each slot; 2 means the slot has been used up.
    sead::SafeArray<s32, 2> mInfoIndex{};  // 0x54

    /// The stop/go state of the info written to each slot.
    sead::SafeArray<s32, 2> mStopGoState{};  // 0x5c

    /// The position of the info written to each slot.
    sead::SafeArray<sead::Vector3f, 2> mInfoPos{
        {sead::Vector3f::zero, sead::Vector3f::zero}};  // 0x64

    /// The stop/go state that the map icon displays (0 = stop, 1 = go).
    s32 mIconStopGoState = 0;  // 0x7c
};
KSYS_CHECK_SIZE_NX150(MapMarkerYunBo, 0x80);

}  // namespace uking::ui
