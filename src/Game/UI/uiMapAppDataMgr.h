#pragma once

#include <container/seadObjList.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "Game/UI/uiMapMarkerPlayer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class MapMarker;
class MapMarkerGuardian;

/// Searches for the map icon of type 2 or 2B that is closest to @a pos within @a radius; writes the
/// icon position to @a out_pos and whether one was found to @a out_found. Returns whether an icon
/// of type 2 or 2B was found.
bool findNearestMapIconType2Or2B(const sead::Vector3f& pos, sead::Vector3f* out_pos,
                                 bool* out_found, f32 radius);

/// Manages the map app's data: markers, actor icons and the state of the map itself.
/// Not decompiled yet; only the members used by other decompiled code are declared here.
class MapAppDataMgr {
    SEAD_SINGLETON_DISPOSER(MapAppDataMgr)
public:
    virtual ~MapAppDataMgr();

    /// Returns the node for @a marker in the focused actor icon list, or null if not present.
    MapMarkerGuardian** findActorIconFocusNodeMaybe(MapMarkerGuardian* marker) {
        for (auto& icon : mFocusedActorIcons) {
            if (icon == marker)
                return &icon;
        }
        return nullptr;
    }

    /// Removes @a node from the focused actor icon list.
    void removeActorIconFocusNodeMaybe(MapMarkerGuardian** node) {
        if (node)
            mFocusedActorIcons.erase(node);
    }

    /// Adds @a marker to the focused actor icon list.
    void addActorIconFocusNode(MapMarkerGuardian* marker);

    /// Records @a position as the position the player was at when the game over happened.
    void recordGameOverPosToHeroPath(const sead::Vector3f& position);

    /// Places a map pin (beacon) at @a pos.
    void placeMapPinWithBeacon(const sead::Vector3f& pos);

    /// Returns the node for @a marker in the visible actor icon list, or null if not present.
    MapMarkerGuardian** findActorIcon(MapMarkerGuardian* marker) {
        for (auto& icon : mVisibleActorIcons) {
            if (icon == marker)
                return &icon;
        }
        return nullptr;
    }

    /// Returns the node for @a marker in the visible marker list, or null if not present.
    MapMarker** findVisibleMarker(MapMarker* marker) {
        for (auto& m : mVisibleMarkers) {
            if (m == marker)
                return &m;
        }
        return nullptr;
    }

    /// Returns the node for @a marker in the focused marker list, or null if not present.
    MapMarker** findFocusedMarker(MapMarker* marker) {
        for (auto& m : mFocusedMarkers) {
            if (m == marker)
                return &m;
        }
        return nullptr;
    }

    /// Returns the node for @a marker in the list of markers whose flags changed.
    MapMarker** findChangedMarker(MapMarker* marker) {
        for (auto& m : mChangedMarkers) {
            if (m == marker)
                return &m;
        }
        return nullptr;
    }

    /// Which icon kinds are visible for each map area. Rows 25..28 hold the per-zoom-level table
    /// the map app icon part indexes with its current zoom level.
    static const u8 sIconKindVisibleByArea[29][26] __attribute__((visibility("hidden")));

    /// The Sheikah Sensor's current search mode.
    s32 getSheikSensorSearchMode() const { return mSheikSensorSearchMode; }

    /// The Sheikah Sensor's current search level.
    s32 getSheikSensorLevel() const;

    /// The actor name of the Sheikah Sensor's slot 0 target.
    void getSheikSensorSlot0ActorName(sead::FixedSafeString<64>* out) const;

    /// @return whether the given map demo type is active.
    bool isMapDemoType(s32 type) const;

    /// Returns whether @a index belongs to the first or third group of stamp places.
    bool isPlaceIndexInGroup0(s32 index) const;

    /// Returns whether @a index belongs to the second group of stamp places.
    bool isPlaceIndexInGroup1(s32 index) const;

    /// Returns the maximum number of stamps the player can place.
    s32 getMarkerCapacity() const;

    /// Returns the number of stamp places that are still free.
    s32 countFreeMarkers() const;

    /// Returns the map pin with the given index, or null if the index is out of range.
    MapMarker* getMapPinByIdx(s32 idx) const;

public:
    // The singleton disposer buffer is the first member, so fields start at 0x28.
    u8 _28[0x120 - 0x28];

    u32 mTowerMask;  // 0x120

    u8 _124[0x1b8 - 0x124];

    /// The number of icons of each type that the map shows, indexed by the icon type
    /// (there are 34 icon types).
    sead::SafeArray<s32, 34> mIconNums;  // 0x1b8

    u8 _240[0x250 - 0x240];

    /// Map markers that are currently shown on the map.
    sead::ObjList<MapMarker*> mVisibleMarkers;  // 0x250

    /// Map markers that currently have focus.
    sead::ObjList<MapMarker*> mFocusedMarkers;  // 0x280

    /// Map markers whose state flags changed and that therefore still have to be processed.
    sead::ObjList<MapMarker*> mChangedMarkers;  // 0x2b0

    u8 _2e0[0x478 - 0x2e0];

    /// The player's icon, used as the reference for area-based visibility.
    MapMarkerPlayer* mPlayerIcon;  // 0x478

    u8 _480[0x4b8 - 0x480];

    /// Set once a DLC warp destination has been placed on the map; also gates the check
    /// animation of the "get item" window's hero-soul icon.
    bool mIsDlcWarpMarkerPlaced;  // 0x4b8
    u8 _4b9[0x4d0 - 0x4b9];

    /// The position of the destination the player will warp to.
    sead::Vector3f mWarpDestPos;  // 0x4d0
    u8 _4dc[0x4e0 - 0x4dc];

    /// The map type of the destination the player will warp to.
    sead::FixedSafeString<64> mWarpDestMapType;  // 0x4e0

    /// The map name (grid cell) of the destination the player will warp to.
    sead::FixedSafeString<64> mWarpDestMapName;  // 0x538

    /// The yaw of the destination the player will warp to.
    f32 mWarpDestAngle;  // 0x590
    u8 _594[0x5a8 - 0x594];

    /// Actor icons that are currently visible on the map.
    sead::ObjList<MapMarkerGuardian*> mVisibleActorIcons;  // 0x5a8

    /// Actor icons that currently have focus.
    sead::ObjList<MapMarkerGuardian*> mFocusedActorIcons;  // 0x5d8

    u8 _608[0x6d4 - 0x608];

    /// The bounds of the currently displayed map area.
    sead::BoundBox2f mMapBounds;  // 0x6d4

    s32 mCurrentMapArea;      // 0x6e4
    s32 mMapAreaChangeTimer;  // 0x6e8

    u8 _6ec[0x800 - 0x6ec];

    s32 mMapMode;  // 0x800

    sead::CriticalSection mCriticalSection;  // 0x808

    s32 mMapScrollEnabled;  // 0x848

    u8 _84c[0x38a8 - 0x84c];

    s32 mSheikSensorSearchMode;  // 0x38a8

    u8 _38ac[0x3920 - 0x38ac];
};
KSYS_CHECK_SIZE_NX150(MapAppDataMgr, 0x3920);

}  // namespace uking::ui
