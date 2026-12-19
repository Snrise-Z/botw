#include "Game/UI/uiMapAppDataMgr.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiManager.h"
#include "Game/UI/uiMapMarker.h"
#include "Game/UI/uiMapMarkerChallenge.h"
#include "Game/UI/uiMapMarkerData.h"
#include "Game/UI/uiMapMarkerDeathPlace.h"
#include "Game/UI/uiMapMarkerDungeon.h"
#include "Game/UI/uiMapMarkerGuardian.h"
#include "Game/UI/uiMapMarkerHeroDungeon.h"
#include "Game/UI/uiMapMarkerHorse.h"
#include "Game/UI/uiMapMarkerKorok.h"
#include "Game/UI/uiMapMarkerLabo.h"
#include "Game/UI/uiMapMarkerMapName.h"
#include "Game/UI/uiMapMarkerMapPin.h"
#include "Game/UI/uiMapMarkerMapStamp.h"
#include "Game/UI/uiMapMarkerMotorcycle.h"
#include "Game/UI/uiMapMarkerPlayer.h"
#include "Game/UI/uiMapMarkerPointGuide.h"
#include "Game/UI/uiMapMarkerRemains.h"
#include "Game/UI/uiMapMarkerStartPoint.h"
#include "Game/UI/uiMapMarkerTower.h"
#include "Game/UI/uiMapMarkerWarpDLC.h"
#include "Game/UI/uiMapMarkerWithLocation.h"
#include "Game/UI/uiMapMarkerWolfLink.h"
#include "Game/UI/uiMapMarkerYunBo.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::ui {

static sead::SafeString sMapIconPosName{"MapApp_MapIconPos"};
static sead::SafeString sMapIconNoName{"MapApp_MapIconNo"};

/// Sets the kind and the icon of a map marker that has no placement data of its own.
static void setMarkerIcon(MapMarker* marker, s32 kind, s32 icon_kind, s32 icon_type) {
    marker->setKind(kind);
    marker->mIconKind = icon_kind;
    marker->mIconType = icon_type;
}

// NON_MATCHING: setData() is not inlined because the overrides live in other translation units
// (two of them are not decompiled yet), so the markers that have placement data are initialised
// by calls instead of inlined code; the list of marker definitions is also walked by checking the
// count and the entry pointer instead of comparing against the end of the list. Same calls,
// conditions and values stored.
void MapAppDataMgr::createMapMarkers(sead::Heap* heap) {
    auto* manager = Manager::instance();

    for (MapMarkerData* data = manager->mMapMarkerDataList.front(); data;
         data = manager->mMapMarkerDataList.next(data)) {
        // The dungeon markers of the Divine Beasts are stored as regular dungeon locations; move
        // them to the icon kind of the Divine Beast dungeons if their flag names one of them.
        if (data->mKind == 2) {
            const sead::SafeString flag_name{data->mFlagName};
            if (flag_name.startsWith("Location_Dungeon")) {
                for (s32 dungeon_num = 0x78; dungeon_num < 0x88; ++dungeon_num) {
                    const sead::FormatFixedSafeString<64> suffix("Dungeon%03d", dungeon_num);
                    if (flag_name.endsWith(suffix)) {
                        data->mKind = 0x2b;
                        break;
                    }
                }
            }
        }

        switch (data->mKind) {
        case 0:
        case 1:
        case 5:
        case 6:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15: {
            auto* marker = new (heap, 8) MapMarkerWithLocation;
            if (!marker)
                continue;
            marker->setData(data);
            mMarkers.pushBack(marker);
            break;
        }
        case 2: {
            auto* marker = new (heap, 8) MapMarkerDungeon;
            if (!marker)
                continue;
            marker->setData(data);
            mMarkers.pushBack(marker);
            break;
        }
        case 3: {
            auto* marker = new (heap, 8) MapMarkerTower;
            if (!marker)
                continue;
            marker->setData(data);
            mMarkers.pushBack(marker);
            break;
        }
        case 4: {
            auto* marker = new (heap, 8) MapMarkerStartPoint;
            if (!marker)
                continue;
            marker->setData(data);
            mMarkers.pushBack(marker);
            break;
        }
        case 7: {
            auto* marker = new (heap, 8) MapMarkerRemains;
            if (!marker)
                continue;
            marker->setData(data);
            if (marker->mVisibleWhenCleared)
                mRemainsElectricCleared = marker;
            else
                mRemainsElectric = marker;
            mMarkers.pushBack(marker);
            break;
        }
        case 8: {
            auto* marker = new (heap, 8) MapMarkerRemains;
            if (!marker)
                continue;
            marker->setData(data);
            if (marker->mVisibleWhenCleared)
                mRemainsFireCleared = marker;
            else
                mRemainsFire = marker;
            mMarkers.pushBack(marker);
            break;
        }
        case 9: {
            auto* marker = new (heap, 8) MapMarkerRemains;
            if (!marker)
                continue;
            marker->setData(data);
            if (marker->mVisibleWhenCleared)
                mRemainsWaterCleared = marker;
            else
                mRemainsWater = marker;
            mMarkers.pushBack(marker);
            break;
        }
        case 10: {
            auto* marker = new (heap, 8) MapMarkerRemains;
            if (!marker)
                continue;
            marker->setData(data);
            if (marker->mVisibleWhenCleared)
                mRemainsWindCleared = marker;
            else
                mRemainsWind = marker;
            mMarkers.pushBack(marker);
            break;
        }
        case 16: {
            auto* marker = new (heap, 8) MapMarkerLabo;
            if (!marker)
                continue;
            marker->setData(data);
            mMarkers.pushBack(marker);
            break;
        }
        case 0x2b: {
            auto* marker = new (heap, 8) MapMarkerHeroDungeon;
            if (!marker)
                continue;
            marker->setData(data);
            mMarkers.pushBack(marker);
            break;
        }
        default:
            break;
        }
    }

    if (!mMarkers.isEmpty()) {
        for (s32 i = 0; i < mMarkers.size(); ++i) {
            MapMarker* marker = mMarkers[i];
            if (marker->mIconType > 0x11)
                continue;
            if (auto* location_marker = sead::DynamicCast<MapMarkerWithLocation>(marker))
                mLocationMarkers.pushBack(location_marker);
        }
    }

    if (!mMarkers.isEmpty()) {
        for (s32 i = 0; i < mMarkers.size(); ++i) {
            MapMarker* marker = mMarkers[i];
            if (marker->mKind != 2)
                continue;
            if (auto* dungeon_marker = sead::DynamicCast<MapMarkerDungeon>(marker))
                mDungeonMarkers.pushBack(dungeon_marker);
        }
    }

    if (!mMarkers.isEmpty()) {
        for (s32 i = 0; i < mMarkers.size(); ++i) {
            MapMarker* marker = mMarkers[i];
            if (marker->mIconType > 0x11)
                continue;
            if (auto* hero_dungeon_marker = sead::DynamicCast<MapMarkerHeroDungeon>(marker))
                mHeroDungeonMarkers.pushBack(hero_dungeon_marker);
        }
    }

    if (!mMarkers.isEmpty()) {
        for (s32 i = 0; i < mMarkers.size(); ++i) {
            MapMarker* marker = mMarkers[i];
            if (marker->mKind != 3)
                continue;
            if (auto* tower_marker = sead::DynamicCast<MapMarkerTower>(marker))
                mTowerMarkers.pushBack(tower_marker);
        }
    }

    // Markers for the Koroks the UI manager keeps track of.
    const s32 num_koroks = manager->mKorokLocations.size();
    for (s32 i = 0; i < num_koroks; ++i) {
        auto* marker = new (heap, 8) MapMarkerKorok;
        if (!marker)
            continue;
        marker->mIndex = i;
        setMarkerIcon(marker, 0x11, 0xb, 0x12);
        auto* korok_location = manager->mKorokLocations.get(i);
        marker->mKorokLocation = korok_location;
        marker->setPos(korok_location->mPos);
        mMarkers.pushBack(marker);
        mKorokMarkers.pushBack(marker);
    }

    {
        auto* marker = new (heap, 8) MapMarkerHorse;
        if (marker) {
            setMarkerIcon(marker, 0x12, 0xc, 0x13);
            mMarkers.pushBack(marker);
            mHorseMarker = marker;
        }
    }

    {
        auto* marker = new (heap, 8) MapMarkerYunBo;
        if (marker) {
            setMarkerIcon(marker, 0x13, 0xd, 0x14);
            mMarkers.pushBack(marker);
            mYunBoMarker = marker;
        }
    }

    {
        auto* marker = new (heap, 8) MapMarkerWolfLink;
        if (marker) {
            setMarkerIcon(marker, 0x14, 0xe, 0x15);
            mMarkers.pushBack(marker);
            mWolfLinkMarker = marker;
        }
    }

    {
        auto* marker = new (heap, 8) MapMarkerMotorcycle;
        if (marker) {
            setMarkerIcon(marker, 0x2c, 0x18, 0x1f);
            mMarkers.pushBack(marker);
            mMotorcycleMarker = marker;
        }
    }

    // One marker for every challenge.
    for (s32 i = 0; i < mChallengeMarkers.capacity(); ++i) {
        auto* marker = new (heap, 8) MapMarkerChallenge;
        if (!marker)
            continue;
        setMarkerIcon(marker, 0x15, 0xf, 0x16);
        mMarkers.pushBack(marker);
        mChallengeMarkers.pushBack(marker);
    }

    // One marker for every point guide that can be set by game data.
    for (s32 i = 0; i < mPointGuideMarkers.capacity(); ++i) {
        auto* marker = new (heap, 8) MapMarkerPointGuide;
        if (!marker)
            continue;
        marker->mIndex = i;
        marker->resolveFlagHandles();
        sead::Vector3f pos{0.0f, 0.0f, 0.0f};
        ksys::gdt::getFlag_MapApp_PointGuidePos(&pos, i);
        marker->setPos(pos);
        setMarkerIcon(marker, 0x16, 0x10, 0x17);
        mMarkers.pushBack(marker);
        mPointGuideMarkers.pushBack(marker);
    }

    // One marker for every location of the map.
    for (s32 i = 0; i < manager->mLocationInfos.size(); ++i) {
        auto* marker = new (heap, 8) MapMarkerMapName;
        if (!marker)
            continue;
        setMarkerIcon(marker, 0x17, 0x11, 0x18);
        auto* location = manager->mLocationInfos.get(i);
        marker->mLocationInfo = location;
        marker->setPos(location->mTranslation);
        mMarkers.pushBack(marker);
        mMapNameMarkers.pushBack(marker);
    }

    // One marker for every location pointer of the map.
    for (s32 i = 0; i < manager->mLocationPointers.size(); ++i) {
        auto* marker = new (heap, 8) MapMarkerMapName;
        if (!marker)
            continue;
        setMarkerIcon(marker, 0x17, 0x11, 0x18);
        auto* pointer = manager->mLocationPointers.get(i);
        marker->mLocationPointer = pointer;
        marker->setPos(pointer->mTranslation);
        mMarkers.pushBack(marker);
        mMapNameMarkers.pushBack(marker);
    }

    // One marker for every place the player can die at.
    for (s32 i = 0; i < mDeathPlaceMarkers.capacity(); ++i) {
        auto* marker = new (heap, 8) MapMarkerDeathPlace;
        if (!marker)
            continue;
        marker->mIndex = i;
        setMarkerIcon(marker, 0x18, 0x12, 0x19);
        mMarkers.pushBack(marker);
        mDeathPlaceMarkers.pushBack(marker);
    }

    {
        auto* marker = new (heap, 8) MapMarkerPlayer;
        if (marker) {
            setMarkerIcon(marker, 0x19, 0x13, 0x1a);
            mMarkers.pushBack(marker);
            mPlayerIcon = marker;
        }
    }

    // One marker for every Guardian icon.
    for (s32 i = 0; i < mGuardianMarkers.capacity(); ++i) {
        auto* marker = new (heap, 8) MapMarkerGuardian;
        if (!marker)
            continue;
        setMarkerIcon(marker, 0x1a, 0x14, 0x1b);
        mMarkers.pushBack(marker);
        mGuardianMarkers.pushBack(marker);
    }

    // One marker for every stamp the player can place.
    for (s32 i = 0; i < mMapStampMarkers.capacity(); ++i) {
        auto* marker = new (heap, 8) MapMarkerMapStamp;
        if (!marker)
            continue;
        marker->mIndex = i;
        marker->mIconKind = 0x15;
        marker->mIconType = 0x1c;
        mMapStampMarkers.pushBack(marker);
    }
    mFirstStampMarker = mMapStampMarkers.isEmpty() ? nullptr : mMapStampMarkers.front();

    // One marker for every pin the player can place.
    for (s32 i = 0; i < mMapPinMarkers.capacity(); ++i) {
        auto* marker = new (heap, 8) MapMarkerMapPin;
        if (!marker)
            continue;
        marker->mIndex = i;
        marker->mIconKind = 0x16;
        marker->mIconType = 0x1d;
        mMapPinMarkers.pushBack(marker);
    }
    mFirstMapPinMarker = mMapPinMarkers.isEmpty() ? nullptr : mMapPinMarkers.front();

    {
        auto* marker = new (heap, 8) MapMarkerWarpDLC;
        if (marker) {
            setMarkerIcon(marker, 0x2a, 0x17, 0x1e);
            mMarkers.pushBack(marker);
            mDlcWarpMarker = marker;
        }
    }

    // The map icons the game data stores are only usable if the position and number arrays have
    // the same size and cover every icon the map can show.
    s32 num_icon_pos = 0;
    s32 num_icon_no = 0;
    ksys::gdt::Manager::instance()->getParam().get().getBuffer()->getVec3fArraySize(
        &num_icon_pos, sMapIconPosName);
    if (num_icon_pos >= 0x69) {
        ksys::gdt::Manager::instance()->getParam().get().getBuffer()->getS32ArraySize(
            &num_icon_no, sMapIconNoName);
        if (num_icon_no >= 0x69 && num_icon_pos == num_icon_no)
            mNumMapIcons = num_icon_no;
    }
}

}  // namespace uking::ui
