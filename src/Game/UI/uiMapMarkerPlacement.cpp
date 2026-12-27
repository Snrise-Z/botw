#include "Game/UI/uiMapMarkerMapPin.h"
#include "Game/UI/uiMapMarkerMapStamp.h"
#include "Game/UI/uiMapMarkerWarpDLC.h"

#include "Game/UI/uiMapAppDataMgr.h"

namespace uking::ui {

namespace {

template <typename T>
T** findMarker(sead::ObjList<T*>& list, T* marker) {
    for (auto& entry : list) {
        if (entry == marker)
            return &entry;
    }
    return nullptr;
}

void removePlacedMarker(MapMarker* marker) {
    auto* mgr = MapAppDataMgr::instance();
    if (auto* entry = findMarker(mgr->mPlacedMarkers, marker)) {
        mgr->mPlacedMarkers.erase(entry);
        mgr->saveMapIconsToGameData();
    }
}

void addPlacedMarker(MapMarker* marker) {
    // Moving an existing marker to the back saves both the removal and the insertion.
    removePlacedMarker(marker);
    auto* mgr = MapAppDataMgr::instance();
    if (auto* entry = mgr->mPlacedMarkers.emplaceBack()) {
        *entry = marker;
        mgr->saveMapIconsToGameData();
    }
}

}  // namespace

s32 MapMarkerMapStamp::getKind() {
    return 5;
}

// NON_MATCHING: the compiler computes the stamp list address earlier during insertion.
void MapMarkerMapStamp::setFocused(bool focused) {
    setFocusedFlag(focused);
    if ((mFlags & 3) == 3) {
        auto& stamps = MapAppDataMgr::instance()->mPlacedStampMarkers;
        if (auto* entry = findMarker(stamps, this))
            stamps.erase(entry);
        if (auto* entry = MapAppDataMgr::instance()->mPlacedStampMarkers.emplaceBack())
            *entry = this;
    }
}

// NON_MATCHING: the placed-marker list address is computed earlier in the insertion path.
void MapMarkerMapStamp::setVisible(bool visible) {
    setVisibleFlag(visible);
    if ((mFlags & 0x30) == 0x30)
        addPlacedMarker(this);
    else if ((mFlags & 0x30) == 0x20)
        removePlacedMarker(this);
}

// NON_MATCHING: after both timer resets, the inlined base destructor copies the two
// default positions through the GOT component by component and pairs stores differently.
MapMarkerMapPin::~MapMarkerMapPin() {
    initDurationTimerSeconds(&mTimerA, 0.0f);
    initDurationTimerSeconds(&mTimerB, 0.0f);
}

s32 MapMarkerMapPin::getKind() {
    return 4;
}

// NON_MATCHING: the compiler computes the pin list address earlier during insertion.
void MapMarkerMapPin::setFocused(bool focused) {
    setFocusedFlag(focused);
    if ((mFlags & 3) == 3) {
        auto& pins = MapAppDataMgr::instance()->mPlacedPinMarkers;
        if (auto* entry = findMarker(pins, this))
            pins.erase(entry);
        if (auto* entry = MapAppDataMgr::instance()->mPlacedPinMarkers.emplaceBack())
            *entry = this;
    }
}

// NON_MATCHING: after the timer reset, the compiler computes the placed-marker list
// address earlier during insertion.
void MapMarkerMapPin::setVisible(bool visible) {
    setVisibleFlag(visible);
    if ((mFlags & 0x30) == 0x30) {
        initDurationTimerSeconds(&mTimerA, 3.0f);
        addPlacedMarker(this);
    } else if ((mFlags & 0x30) == 0x20) {
        removePlacedMarker(this);
        initDurationTimerSeconds(&mTimerB, 0.0f);
    }
}

// NON_MATCHING: the compiler computes the placed-marker list address earlier during insertion.
void MapMarkerWarpDLC::setVisible(bool visible) {
    MapMarker::setVisible(visible);
    if ((mFlags & 0x30) == 0x30)
        addPlacedMarker(this);
}

}  // namespace uking::ui
