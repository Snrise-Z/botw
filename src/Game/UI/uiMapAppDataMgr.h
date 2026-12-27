#pragma once

#include <container/seadFreeList.h>
#include <container/seadObjList.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiMapMarkerPlayer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class MapMarker;
class MapMarkerChallenge;
class MapMarkerDeathPlace;
class MapMarkerDungeon;
class MapMarkerGuardian;
class MapMarkerHeroDungeon;
class MapMarkerHorse;
class MapMarkerKorok;
class MapMarkerMapName;
class MapMarkerMapPin;
class MapMarkerMapStamp;
class MapMarkerMotorcycle;
class MapMarkerPlayer;
class MapMarkerPointGuide;
class MapMarkerRemains;
class MapMarkerTower;
class MapMarkerWarpDLC;
class MapMarkerWithLocation;
class MapMarkerWolfLink;
class MapMarkerYunBo;

/// Searches for the map icon of type 2 or 2B that is closest to @a pos within @a radius; writes the
/// icon position to @a out_pos and whether one was found to @a out_found. Returns whether an icon
/// of type 2 or 2B was found.
bool findNearestMapIconType2Or2B(const sead::Vector3f& pos, sead::Vector3f* out_pos,
                                 bool* out_found, f32 radius);

/// Set while a second tower was activated without the Sheikah Sensor having been obtained.
extern bool sIsSecondTowerActivatedWithoutSensor __attribute__((visibility("hidden")));

/// Manages the map app's data: markers, actor icons and the state of the map itself.
/// Not decompiled yet; only the members used by other decompiled code are declared here.
class MapAppDataMgr {
    SEAD_SINGLETON_DISPOSER(MapAppDataMgr)
public:
    /// One entry of MapAppDataMgr::mDemoStepNames: the name of a map demo step. The name is held
    /// in a polymorphic object, so the vtable pointer precedes the string.
    class DemoStepName {
    public:
        virtual ~DemoStepName();

        sead::FixedSafeString<64> mName;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(DemoStepName, 0x60);

    /// The names of the map demo steps, indexed by the step's demo type.
    class DemoStepNameTable {
    public:
        DemoStepName mNames[12];  // 0x00
    };
    KSYS_CHECK_SIZE_NX150(DemoStepNameTable, 0x480);

    /// One step of a map demo sequence: which step it is and how long it lasts.
    class DemoStep {
    public:
        virtual ~DemoStep();

        /// Index into MapAppDataMgr::mDemoStepNames of the step's name.
        s32 mStepType;  // 0x08
        /// How long the step lasts, in seconds.
        f32 mDuration;  // 0x0c
        /// The text the step is displayed with.
        sead::FixedSafeString<128> mLabel;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(DemoStep, 0xa8);

    /// A map demo sequence: the ordered steps it consists of and its display name.
    class DemoSequence {
    public:
        virtual ~DemoSequence();

        sead::SafeArray<DemoStep, 12> mSteps;  // 0x08
        sead::FixedSafeString<128> mName;      // 0x7e8
        /// Index of the last added step, or -1 if no step has been added yet.
        s32 mLastStepIndex;  // 0x880

        /// Appends a step of the given type. @return false if the sequence is already full.
        bool addStep(s32 stepType) {
            if (mLastStepIndex > mSteps.size() - 1)
                return false;

            ++mLastStepIndex;
            mSteps[mLastStepIndex].mStepType = stepType;
            mSteps[mLastStepIndex].mDuration = 0.0f;
            updateDemoSequenceStepLabels(*this);
            return true;
        }

    private:
        friend void updateDemoSequenceStepLabels(DemoSequence& seq);
    };
    KSYS_CHECK_SIZE_NX150(DemoSequence, 0x888);

    /// A point guide icon that is queued to be shown on the map. The icon's position is copied
    /// into the pooled entry; the trailing word is not read by decompiled code yet.
    struct PointGuideIcon {
        sead::Vector3f mPos;  // 0x00
        u32 mField;           // 0x0c
    };
    KSYS_CHECK_SIZE_NX150(PointGuideIcon, 0x10);

    /// The activation state of a Sheikah tower.
    class TowerInfo {
    public:
        virtual ~TowerInfo();

        /// The tower's number (1..15), or -1 if unset.
        s32 mTowerIndex;  // 0x08
        /// Whether the tower has been activated and its map area unlocked.
        s32 mStateFlags;  // 0x0c
    };
    KSYS_CHECK_SIZE_NX150(TowerInfo, 0x10);

    virtual ~MapAppDataMgr();

    /// Creates a map marker for every map marker definition, plus the markers of the icons that
    /// the UI manager manages (Koroks, stamps, pins, ...), and sorts them into the icon lists.
    void createMapMarkers(sead::Heap* heap);

    /// Counts how many markers of each icon type have to be created and stores the numbers the
    /// map app needs to size its buffers.
    void initMapMarkerCounts();

    /// Allocates the marker buffers for every icon type from @a heap.
    void allocMapMarkerBuffers(sead::Heap* heap);

    /// Assigns the display names of the map demo steps.
    void assignMapStateStrings();

    /// Adds the names and the steps of the four scripted map demo sequences.
    void buildMapDemoSequences();

    /// Resets the map icons and the state of the current map demo step.
    void resetIconsAndMapDemoStep();

    /// Resets the map icons and reloads the stamps from the game data.
    void resetIconsAndLoadMapStamps(bool arg);

    /// Releases the marker buffers and clears the state that refers to them.
    void freeMapDataAndClearStrings();

    /// Releases the marker buffers of every icon type.
    void freeMapMarkerBuffers();

    /// Recomputes the tower activation mask from the game data.
    void updateActivatedTowerMask();

    /// Resets the actor links of the Guardian icons and the lists of visible and focused ones.
    void resetMapIconActorsAndLists();

    /// @return whether the map can currently be scrolled.
    bool isMapScrollEnabledMaybe() const;

    /// Stops scrolling the map to the marker that was just placed.
    void cancelMarkerPlacedFocus();

    /// Binds the Guardian icons to the Guardian actors of the current stage.
    void bindPlacementActorIcons();

    /// Clears the focus flags of every Guardian icon.
    void clearMapIconFlags();

    /// Updates the tower area of the player's icon and the visibility of the Guardian icons.
    void updateIconTowerAreas();

    /// Resets the running map demo step and its timer.
    void resetMapDemoStep();

    /// Places the map icon of @a type at @a pos.
    void placeIconByTypeAtPos(s32 type, const sead::Vector3f& pos);

    /// Loads the point guide quests from the game data. @a arg is passed to the quest loader.
    void initPointGuideQuestFromGameData(bool arg);

    /// Updates the icons of the point guide quests.
    void updatePointGuideQuestIcons();

    /// @return the type of the active map demo, or 6 if no map demo is active.
    u16 getMapDemoType() const {
        if (mMapDemoType.isZero())
            return 6;
        return mMapDemoType.countContinuousOffBitFromRight();
    }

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

    /// Saves the placed markers in list order and clears the remaining game data slots.
    void saveMapIconsToGameData();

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

    /// @return whether the Sheikah Sensor's search is currently enabled.
    /// The body (0x7100966e9c) has not been decompiled yet; only its signature is known.
    bool isSheikSensorSearchEnabled() const;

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

    /// Whether the map data (markers and icons) is ready to be used. Set while a stage is being
    /// reset and cleared when the stage is unloaded.
    bool mIsMapReady = false;  // 0x28
    u8 _29[0x30 - 0x29];       // 0x29

    /// The activation state of every Sheikah tower, in tower order.
    sead::SafeArray<TowerInfo, 15> mTowers;  // 0x30

    /// Bit @c i is set if the tower with number @c i has been activated.
    u32 mTowerMask;  // 0x120

    u8 _124[0x130 - 0x124];  // 0x124

    /// The number of map markers of each icon type that have to be allocated, indexed by the
    /// icon type (there are 34 icon types).
    sead::SafeArray<s32, 34> mMarkerCounts;  // 0x130

    /// The number of icons of each type that the map shows, indexed by the icon type
    /// (there are 34 icon types).
    sead::SafeArray<s32, 34> mIconNums;  // 0x1b8

    /// Every map marker that is not a stamp or a pin.
    sead::PtrArray<MapMarker> mMarkers;  // 0x240

    /// Map markers that are currently shown on the map.
    sead::ObjList<MapMarker*> mVisibleMarkers;  // 0x250

    /// Map markers that currently have focus.
    sead::ObjList<MapMarker*> mFocusedMarkers;  // 0x280

    /// Map markers whose state flags changed and that therefore still have to be processed.
    sead::ObjList<MapMarker*> mChangedMarkers;  // 0x2b0

    /// The map markers whose icon kind is shown on the map (icon type at most 0x11).
    sead::PtrArray<MapMarkerWithLocation> mLocationMarkers;  // 0x2e0

    /// The dungeon markers.
    sead::PtrArray<MapMarkerDungeon> mDungeonMarkers;  // 0x2f0

    /// The markers for the dungeons that belong to the Divine Beasts.
    sead::PtrArray<MapMarkerHeroDungeon> mHeroDungeonMarkers;  // 0x300

    /// The Sheikah tower markers.
    sead::PtrArray<MapMarkerTower> mTowerMarkers;  // 0x310

    /// The Divine Beast markers that are shown before the beast is cleared.
    MapMarkerRemains* mRemainsFire;      // 0x320
    MapMarkerRemains* mRemainsWater;     // 0x328
    MapMarkerRemains* mRemainsElectric;  // 0x330
    MapMarkerRemains* mRemainsWind;      // 0x338

    /// The Divine Beast markers that are shown after the beast is cleared.
    MapMarkerRemains* mRemainsFireCleared;      // 0x340
    MapMarkerRemains* mRemainsWaterCleared;     // 0x348
    MapMarkerRemains* mRemainsElectricCleared;  // 0x350
    MapMarkerRemains* mRemainsWindCleared;      // 0x358

    /// The Korok markers.
    sead::PtrArray<MapMarkerKorok> mKorokMarkers;  // 0x360

    /// The marker that shows the player's horse.
    MapMarkerHorse* mHorseMarker;  // 0x370

    /// The marker that shows Yunobo.
    MapMarkerYunBo* mYunBoMarker;  // 0x378

    /// The marker that shows Wolf Link.
    MapMarkerWolfLink* mWolfLinkMarker;  // 0x380

    /// The marker that shows the Master Cycle Zero.
    MapMarkerMotorcycle* mMotorcycleMarker;  // 0x388

    /// The challenge markers.
    sead::PtrArray<MapMarkerChallenge> mChallengeMarkers;  // 0x390

    /// The challenge marker whose icon is currently focused; reset together with the challenge
    /// marker buffers (no decompiled function reads it yet).
    MapMarker* mChallengeMarker;  // 0x3a0

    /// Whether the positions of the point guide icons changed and the icons have to be refreshed.
    bool mPointGuideIconsChanged = false;  // 0x3a8
    u8 _3a9[0x3b0 - 0x3a9];                // 0x3a9

    /// The point guide icons that are currently queued to be shown on the map.
    sead::PtrArray<PointGuideIcon> mPointGuideIcons;  // 0x3b0
    /// The free list the queued point guide icons are recycled through.
    sead::FreeList mPointGuideIconFreeList;  // 0x3c0
    u8 _3d0[0x448 - 0x3d0];                  // 0x3d0

    /// The markers of the point guides set by game data.
    sead::PtrArray<MapMarkerPointGuide> mPointGuideMarkers;  // 0x448

    /// The markers that show the names of the map's locations.
    sead::PtrArray<MapMarkerMapName> mMapNameMarkers;  // 0x458

    /// The markers that show where the player died.
    sead::PtrArray<MapMarkerDeathPlace> mDeathPlaceMarkers;  // 0x468

    /// The player's icon, used as the reference for area-based visibility.
    MapMarkerPlayer* mPlayerIcon;  // 0x478

    /// The marker of the DLC warp destination.
    MapMarkerWarpDLC* mDlcWarpMarker;  // 0x480

    u8 _488[0x4b8 - 0x488];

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
    u8 _594[0x598 - 0x594];

    /// The Guardian markers.
    sead::PtrArray<MapMarkerGuardian> mGuardianMarkers;  // 0x598

    /// Actor icons that are currently visible on the map.
    sead::ObjList<MapMarkerGuardian*> mVisibleActorIcons;  // 0x5a8

    /// Actor icons that currently have focus.
    sead::ObjList<MapMarkerGuardian*> mFocusedActorIcons;  // 0x5d8

    u8 _608[0x610 - 0x608];

    /// The stamp markers.
    sead::PtrArray<MapMarkerMapStamp> mMapStampMarkers;  // 0x610

    /// The stamp markers that are placed on the map and can be edited.
    sead::ObjList<MapMarkerMapStamp*> mPlacedStampMarkers;  // 0x620

    /// The first stamp marker, or null if the player has no stamps.
    MapMarkerMapStamp* mFirstStampMarker;  // 0x650

    /// The map pin markers.
    sead::PtrArray<MapMarkerMapPin> mMapPinMarkers;  // 0x658

    /// The map pins that are placed on the map and can be edited.
    sead::ObjList<MapMarkerMapPin*> mPlacedPinMarkers;  // 0x668

    /// The first map pin marker, or null if the player has no map pins.
    MapMarkerMapPin* mFirstMapPinMarker;  // 0x698

    /// Every marker the player has placed (stamps, pins and the DLC warp destination).
    sead::ObjList<MapMarker*> mPlacedMarkers;  // 0x6a0

    /// The number of map icons whose number and position are stored in the game data.
    s32 mNumMapIcons;  // 0x6d0

    /// The bounds of the currently displayed map area.
    sead::BoundBox2f mMapBounds;  // 0x6d4

    s32 mCurrentMapArea;      // 0x6e4
    s32 mMapAreaChangeTimer;  // 0x6e8

    /// Whether a marker that was just placed is focused and the map should scroll to it once the
    /// timer below ends.
    bool mMarkerPlacedFocusActive = false;  // 0x6ec
    u8 _6ed[0x6f0 - 0x6ed];                 // 0x6ed

    /// Counts down until the map scrolls to the newly placed marker.
    DurationTimer mMarkerPlacedFocusTimer;  // 0x6f0
    u8 _708[0x800 - 0x708];                 // 0x708

    s32 mMapMode;  // 0x800

    sead::CriticalSection mCriticalSection;  // 0x808

    s32 mMapScrollEnabled;  // 0x848

    u8 _84c[0x8f0 - 0x84c];  // 0x84c

    /// Whether the DRC (Wii U GamePad) map app is active.
    bool mDrcAppFlag;  // 0x8f0
    /// The value of mDrcAppFlag before the last change.
    bool mPrevDrcAppFlag;  // 0x8f1

    u8 _8f2[0x8f8 - 0x8f2];  // 0x8f2

    /// The names of the map demo steps.
    DemoStepNameTable mDemoStepNames;  // 0x8f8

    /// The map demo sequences, indexed by the map demo type.
    sead::SafeArray<DemoSequence, 5> mDemoSequences;  // 0xd78

    u8 _3820[0x3830 - 0x3820];  // 0x3820

    /// The index of the map demo step that is currently running.
    s32 mMapDemoStep;  // 0x3830

    u8 _3834[0x3840 - 0x3834];  // 0x3834

    /// The timer that controls how long the current map demo step lasts.
    DurationTimer mMapDemoStepTimer;  // 0x3840

    /// Whether the map demo step timer is running.
    bool mMapDemoStepTimerActive;  // 0x3858

    u8 _3859[0x3860 - 0x3859];  // 0x3859

    /// The map demo types that are currently available; the lowest set bit is the type of the
    /// running map demo, and zero means no map demo is running.
    sead::BitFlag16 mMapDemoType;  // 0x3860

    u8 _3862[0x38a8 - 0x3862];  // 0x3862

    s32 mSheikSensorSearchMode;  // 0x38a8

    u8 _38ac[0x38d8 - 0x38ac];  // 0x38ac

    /// Whether the Sheikah Sensor search is enabled.
    bool mSheikSensorSearchEnabled;  // 0x38d8
    /// The value of mSheikSensorSearchEnabled before the last change.
    bool mPrevSheikSensorSearchEnabled;  // 0x38d9

    u8 _38da[0x3920 - 0x38da];
};
KSYS_CHECK_SIZE_NX150(MapAppDataMgr, 0x3920);

/// Rebuilds the labels of every step of the given map demo sequence.
void updateDemoSequenceStepLabels(MapAppDataMgr::DemoSequence& seq);

}  // namespace uking::ui
