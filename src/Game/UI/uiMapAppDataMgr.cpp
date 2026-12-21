#include "Game/UI/uiMapAppDataMgr.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/RadarMgr.h"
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
#include "Game/UI/uiScreenMainScreen.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::ui {

static sead::SafeString sMapIconPosName{"MapApp_MapIconPos"};
static sead::SafeString sMapIconNoName{"MapApp_MapIconNo"};

/// The actor profile of the Guardians whose icons are bound to placement actors.
static sead::SafeString sGuardianProfileName{"Guardian"};

/// Set while a second tower was activated without the Sheikah Sensor having been obtained.
bool sIsSecondTowerActivatedWithoutSensor = false;

/// Sets the kind and the icon of a map marker that has no placement data of its own.
static void setMarkerIcon(MapMarker* marker, s32 kind, s32 icon_kind, s32 icon_type) {
    marker->setKind(kind);
    marker->mIconKind = icon_kind;
    marker->mIconType = icon_type;
}

// NON_MATCHING: setData() is not inlined because the overrides live in other translation units
// (two of them are not decompiled yet), so the markers that have placement data are initialised
// by calls instead of inlined code, and the list of marker definitions is walked with front() and
// next() instead of comparing the node pointer against the end of the list.
void MapAppDataMgr::createMapMarkers(sead::Heap* heap) {
    auto* manager = Manager::instance();

    for (MapMarkerData* data = manager->mMapMarkerDataList.front(); data;
         data = manager->mMapMarkerDataList.next(data)) {
        // The dungeon markers of the Divine Beasts are stored as regular dungeon locations and are
        // recognized by their flag name; any other dungeon location is skipped entirely.
        if (data->mKind == 2) {
            const sead::SafeString flag_name{data->mFlagName};
            if (!flag_name.startsWith("Location_Dungeon"))
                continue;
            for (s32 dungeon_num = 0x78; dungeon_num < 0x88; ++dungeon_num) {
                const sead::FormatFixedSafeString<64> suffix("Dungeon%03d", dungeon_num);
                if (flag_name.endsWith(suffix)) {
                    data->mKind = 0x2b;
                    break;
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
            if (marker->mKind != 0x2b)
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
    ksys::gdt::Manager::instance()->getParam().get1().getBuffer()->getVec3fArraySize(
        &num_icon_pos, sMapIconPosName);
    if (num_icon_pos >= 0x69) {
        ksys::gdt::Manager::instance()->getParam().get1().getBuffer()->getS32ArraySize(
            &num_icon_no, sMapIconNoName);
        if (num_icon_no >= 0x69 && num_icon_pos == num_icon_no)
            mNumMapIcons = num_icon_no;
    }
}

// Icon kind and type for every marker kind, indexed by MapMarkerData::mKind.
static const s32 sMarkerIconKinds[][2] = {
    {0x0, 0x0},   {0x1, 0x1},   {0x2, 0x2},   {0x3, 0x3},   {0x4, 0x4},   {0x5, 0x5},
    {0x6, 0x6},   {0x7, 0x7},   {0x7, 0x8},   {0x7, 0x9},   {0x7, 0xa},   {0x8, 0xb},
    {0x8, 0xc},   {0x8, 0xd},   {0x8, 0xe},   {0x8, 0xf},   {0x9, 0x10},  {0xb, 0x12},
    {0xc, 0x13},  {0xd, 0x14},  {0xe, 0x15},  {0xf, 0x16},  {0x10, 0x17}, {0x11, 0x18},
    {0x12, 0x19}, {0x13, 0x1a}, {0x14, 0x1b}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c},
    {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c}, {0x15, 0x1c},
    {0x15, 0x1c}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d}, {0x16, 0x1d},
    {0x17, 0x1e}, {0xa, 0x11},  {0x18, 0x1f}, {0x19, 0x21},
};

// NON_MATCHING: the marker definition list is walked with the front()/next() helpers, which
// check the list count and are transcribed as extra pointer arithmetic, instead of comparing the
// node pointer against the end of the list; the icon numbers are also stored in a different
// order and the marker type is spilled to the stack. The counts that are computed are identical.
void MapAppDataMgr::initMapMarkerCounts() {
    mMarkerCounts.fill(0);

    auto* manager = Manager::instance();
    for (MapMarkerData* data = manager->mMapMarkerDataList.front(); data;
         data = manager->mMapMarkerDataList.next(data)) {
        if (data->mKind == -1)
            continue;

        s32 type = sMarkerIconKinds[sead::Mathi::clamp(data->mKind, 0, 0x2d)][1];
        if (type >= 34)
            type = 0;
        ++mMarkerCounts[type];
    }

    mMarkerCounts[0x12] = manager->mKorokLocations.size();
    mMarkerCounts[0x13] = 1;
    mMarkerCounts[0x14] = 1;
    mMarkerCounts[0x15] = 1;
    mMarkerCounts[0x16] = 5;
    mMarkerCounts[0x17] = 0;
    mMarkerCounts[0x18] = manager->mLocationInfos.size() + manager->mLocationPointers.size();
    mMarkerCounts[0x19] = 1;
    mMarkerCounts[0x1a] = 1;
    mMarkerCounts[0x1b] = 150;
    mMarkerCounts[0x1c] = 100;
    mMarkerCounts[0x1d] = 5;
    mMarkerCounts[0x1e] = 1;
    mMarkerCounts[0x1f] = 1;

    mIconNums[0] = mMarkerCounts[0];
    mIconNums[1] = mMarkerCounts[1];
    mIconNums[2] = mMarkerCounts[2];
    mIconNums[3] = mMarkerCounts[3];
    mIconNums[4] = mMarkerCounts[4];
    mIconNums[5] = mMarkerCounts[5];
    mIconNums[6] = mMarkerCounts[6];
    mIconNums[7] = mMarkerCounts[7];
    mIconNums[8] = mMarkerCounts[8];
    mIconNums[9] = mMarkerCounts[9];
    mIconNums[10] = mMarkerCounts[10];
    mIconNums[11] = 5;
    mIconNums[12] = 5;
    mIconNums[13] = 8;
    mIconNums[14] = mMarkerCounts[14];
    mIconNums[15] = mMarkerCounts[15];
    mIconNums[16] = mMarkerCounts[16];
    mIconNums[17] = mMarkerCounts[17];
    mIconNums[18] = mMarkerCounts[18];
    mIconNums[19] = mMarkerCounts[19];
    mIconNums[20] = mMarkerCounts[20];
    mIconNums[21] = mMarkerCounts[21];
    mIconNums[22] = mMarkerCounts[22];
    mIconNums[23] = mMarkerCounts[23];
    mIconNums[24] = 70;
    mIconNums[25] = mMarkerCounts[25];
    mIconNums[26] = mMarkerCounts[26];
    mIconNums[27] = 20;
    mIconNums[28] = mMarkerCounts[28];
    mIconNums[29] = mMarkerCounts[29];
    mIconNums[30] = mMarkerCounts[30];
    mIconNums[31] = mMarkerCounts[31];
    mIconNums[32] = 9;
    mIconNums[33] = 0;
}

// NON_MATCHING: the two passes over the icon counts are generated differently: this build merges
// the skipped stamp/pin type test into a single bit test and fully unrolls the location icon
// total without the array bounds check, while the original branches on each skipped type and
// reloads every entry through the bounds check; the totals and buffer sizes are identical.
void MapAppDataMgr::allocMapMarkerBuffers(sead::Heap* heap) {
    s32 num = 0;
    for (s32 i = 0; i < 34; ++i) {
        if (i != 0x1c && i != 0x1d)
            num += mMarkerCounts[i];
    }
    if (num > 0) {
        mMarkers.allocBuffer(num, heap);
        mVisibleMarkers.allocBuffer(num, heap);
        mFocusedMarkers.allocBuffer(num, heap);
        mChangedMarkers.allocBuffer(num, heap);
    }

    s32 num_location_markers = 0;
    for (s32 i = 0; i < 0x12; ++i)
        num_location_markers += mMarkerCounts[i];
    if (num_location_markers > 0)
        mLocationMarkers.allocBuffer(num_location_markers, heap);

    if (mMarkerCounts[2] > 0)
        mDungeonMarkers.allocBuffer(mMarkerCounts[2], heap);
    if (mMarkerCounts[0x11] > 0)
        mHeroDungeonMarkers.allocBuffer(mMarkerCounts[0x11], heap);
    if (mMarkerCounts[3] > 0)
        mTowerMarkers.allocBuffer(mMarkerCounts[3], heap);
    if (mMarkerCounts[0x12] > 0)
        mKorokMarkers.allocBuffer(mMarkerCounts[0x12], heap);
    if (mMarkerCounts[0x16] > 0) {
        mChallengeMarkers.allocBuffer(mMarkerCounts[0x16], heap);
        mChallengeMarker = nullptr;
    }
    if (mMarkerCounts[0x17] > 0)
        mPointGuideMarkers.allocBuffer(mMarkerCounts[0x17], heap);
    if (mMarkerCounts[0x18] > 0)
        mMapNameMarkers.allocBuffer(mMarkerCounts[0x18], heap);
    if (mMarkerCounts[0x19] > 0)
        mDeathPlaceMarkers.allocBuffer(mMarkerCounts[0x19], heap);

    if (mMarkerCounts[0x1c] > 0) {
        mMapStampMarkers.allocBuffer(mMarkerCounts[0x1c], heap);
        mPlacedStampMarkers.allocBuffer(mMarkerCounts[0x1c], heap);
    }
    if (mMarkerCounts[0x1b] > 0) {
        mGuardianMarkers.allocBuffer(mMarkerCounts[0x1b], heap);
        mVisibleActorIcons.allocBuffer(mMarkerCounts[0x1b], heap);
        mFocusedActorIcons.allocBuffer(mMarkerCounts[0x1b], heap);
    }
    if (mMarkerCounts[0x1d] > 0) {
        mMapPinMarkers.allocBuffer(mMarkerCounts[0x1d], heap);
        mPlacedPinMarkers.allocBuffer(mMarkerCounts[0x1d], heap);
    }

    const s32 num_placed = mMarkerCounts[0x1c] + mMarkerCounts[0x1d] + mMarkerCounts[0x1e];
    if (num_placed > 0)
        mPlacedMarkers.allocBuffer(num_placed, heap);
}

void MapAppDataMgr::assignMapStateStrings() {
    mDemoStepNames.mNames[0].mName = "待ち";
    mDemoStepNames.mNames[1].mName = "オープン前";
    mDemoStepNames.mNames[2].mName = "光出現";
    mDemoStepNames.mNames[3].mName = "光待ち";
    mDemoStepNames.mNames[4].mName = "光消える";
    mDemoStepNames.mNames[5].mName = "ズームイン";
    mDemoStepNames.mNames[6].mName = "ガーディアン表示";
    mDemoStepNames.mNames[7].mName = "マップ塔のワープを有効化";
    mDemoStepNames.mNames[8].mName = "フローからのクローズ待ち";
    mDemoStepNames.mNames[9].mName = "シーカーセンサーのダウンロード";
    mDemoStepNames.mNames[10].mName = "シーカーセンサープラスのダウンロード";
    mDemoStepNames.mNames[11].mName = "シーカーセンサーアイコンの移動中";
}

// NON_MATCHING: the check whether a sequence still has room for another step is encoded as a
// signed comparison against 12 instead of the original's against 11; the sequences, their names
// and their steps are identical.
void MapAppDataMgr::buildMapDemoSequences() {
    static const s32 sTowerDemoSteps[] = {0, 2, 3, 4, 5, 6, 7, 8};
    static const s32 sTowerDemoWithSensorSteps[] = {0, 2, 3, 4, 5, 6, 7, 9, 11, 8};
    static const s32 sSensorDownloadSteps[] = {0, 9, 11, 8};
    static const s32 sSensorPlusDownloadSteps[] = {0, 10, 11, 8};

    {
        DemoSequence& seq = mDemoSequences[1];
        seq.mName.copy("マップ塔デモ");
#pragma clang loop unroll(full)
        for (s32 step_type : sTowerDemoSteps) {
            if (!seq.addStep(step_type))
                break;
        }
    }

    {
        DemoSequence& seq = mDemoSequences[2];
        seq.mName.copy("マップ塔デモ（シーカーセンサーダウンロード演出込）");
#pragma clang loop unroll(full)
        for (s32 step_type : sTowerDemoWithSensorSteps) {
            if (!seq.addStep(step_type))
                break;
        }
    }

    {
        DemoSequence& seq = mDemoSequences[3];
        seq.mName.copy("シーカーセンサーのダウンロード演出");
#pragma clang loop unroll(full)
        for (s32 step_type : sSensorDownloadSteps) {
            if (!seq.addStep(step_type))
                break;
        }
    }

    {
        DemoSequence& seq = mDemoSequences[4];
        seq.mName.copy("シーカーセンサープラスのダウンロード演出");
#pragma clang loop unroll(full)
        for (s32 step_type : sSensorPlusDownloadSteps) {
            if (!seq.addStep(step_type))
                break;
        }
    }
}

void MapAppDataMgr::resetIconsAndMapDemoStep() {
    resetIconsAndLoadMapStamps(false);

    mMapDemoStep = 0;

    f32 duration = 0.0f;
    if (getMapDemoType() != 6) {
        const u16 type = getMapDemoType();
        if (static_cast<u32>(mMapDemoStep) < mDemoSequences[type].mSteps.size())
            duration = mDemoSequences[type].mSteps[mMapDemoStep].mDuration;
    }

    initDurationTimerSeconds(&mMapDemoStepTimer, duration);
}

// NON_MATCHING: the search for the first free map pin is turned into a conditional-select loop
// that reads the marker flags as a word, while the original branches and reads them as a byte;
// the located pin and every reset are identical.
void MapAppDataMgr::resetIconsAndLoadMapStamps(bool arg) {
    for (auto& marker : mLocationMarkers)
        marker.resetState();

    for (auto& marker : mTowerMarkers) {
        if (sead::DynamicCast<MapMarkerTower>(&marker))
            marker.mFlag200State = (marker.mFlags & (1 << 17)) != 0;
    }

    {
        mCriticalSection.lock();
        for (auto& marker : mGuardianMarkers)
            marker.resetState();
        mCriticalSection.unlock();
    }

    for (auto& marker : mKorokMarkers)
        marker.resetState();

    if (mHorseMarker)
        mHorseMarker->resetState();
    if (mYunBoMarker)
        mYunBoMarker->resetState();
    if (mWolfLinkMarker)
        mWolfLinkMarker->resetState();
    if (mMotorcycleMarker)
        mMotorcycleMarker->resetState();
    if (mPlayerIcon)
        mPlayerIcon->resetState();

    for (auto& marker : mMapNameMarkers)
        marker.resetState();

    for (auto& marker : mDeathPlaceMarkers)
        marker.resetState();

    initPointGuideQuestFromGameData(arg);
    updatePointGuideQuestIcons();

    for (auto& marker : mPointGuideMarkers)
        marker.resetState();

    for (auto& marker : mMapStampMarkers)
        marker.resetState();

    for (auto& marker : mMapStampMarkers) {
        if ((marker.mFlags & (1 << 4)) == 0) {
            mFirstStampMarker = &marker;
            break;
        }
    }

    for (auto& marker : mMapPinMarkers)
        marker.resetState();

    MapMarkerMapPin* first_free_pin = nullptr;
    for (auto& marker : mMapPinMarkers) {
        if ((marker.mFlags & (1 << 4)) == 0) {
            first_free_pin = &marker;
            break;
        }
    }
    mFirstMapPinMarker = first_free_pin;

    if (mDlcWarpMarker) {
        mDlcWarpMarker->resetState();
        mIsDlcWarpMarkerPlaced = false;
    }

    mPlacedMarkers.clear();

    for (s32 i = 0; i < mNumMapIcons; ++i) {
        sead::Vector3f pos{0.0f, 0.0f, 0.0f};
        ksys::gdt::getFlag_MapApp_MapIconPos(&pos, i);
        const s32 type = ksys::gdt::getFlag_MapApp_MapIconNo(i);
        if (static_cast<u32>(type) <= 0x2cu && pos.x > -100000.0f)
            placeIconByTypeAtPos(type, pos);
    }
}

void MapAppDataMgr::freeMapDataAndClearStrings() {
#pragma clang loop unroll(disable)
    for (TowerInfo& tower : mTowers) {
        tower.mTowerIndex = -1;
        tower.mStateFlags = 0;
    }

    freeMapMarkerBuffers();

    for (s32 i = 0; i < mDemoSequences.size(); ++i) {
        mDemoSequences[i].mName.clear();
        mDemoSequences[i].mLastStepIndex = -1;
    }
}

void MapAppDataMgr::freeMapMarkerBuffers() {
    for (MapMarker **it = mMarkers.data(), **end = mMarkers.dataEnd(); it != end; ++it)
        delete *it;
    mMarkers.clear();
    mMarkers.freeBuffer();

    mVisibleMarkers.clear();
    mVisibleMarkers.freeBuffer();
    mFocusedMarkers.clear();
    mFocusedMarkers.freeBuffer();
    mChangedMarkers.clear();
    mChangedMarkers.freeBuffer();

    mLocationMarkers.clear();
    mLocationMarkers.freeBuffer();
    mDungeonMarkers.clear();
    mDungeonMarkers.freeBuffer();
    mHeroDungeonMarkers.clear();
    mHeroDungeonMarkers.freeBuffer();
    mTowerMarkers.clear();
    mTowerMarkers.freeBuffer();

    mRemainsFire = nullptr;
    mRemainsWater = nullptr;
    mRemainsElectric = nullptr;
    mRemainsWind = nullptr;
    mRemainsFireCleared = nullptr;
    mRemainsWaterCleared = nullptr;
    mRemainsElectricCleared = nullptr;
    mRemainsWindCleared = nullptr;
    mKorokMarkers.clear();
    mKorokMarkers.freeBuffer();

    mHorseMarker = nullptr;
    mYunBoMarker = nullptr;
    mWolfLinkMarker = nullptr;
    mMotorcycleMarker = nullptr;
    mChallengeMarkers.clear();
    mChallengeMarkers.freeBuffer();
    mChallengeMarker = nullptr;

    for (s32 i = 0; i < mPointGuideIcons.size(); ++i)
        mPointGuideIconFreeList.free(mPointGuideIcons[i]);
    mPointGuideIcons.clear();
    mPointGuideMarkers.clear();
    mPointGuideMarkers.freeBuffer();

    mMapNameMarkers.clear();
    mMapNameMarkers.freeBuffer();
    mDeathPlaceMarkers.clear();
    mDeathPlaceMarkers.freeBuffer();
    mPlayerIcon = nullptr;

    for (MapMarkerGuardian **it = mGuardianMarkers.data(), **end = mGuardianMarkers.dataEnd();
         it != end; ++it)
        delete *it;
    mGuardianMarkers.clear();
    mGuardianMarkers.freeBuffer();
    mVisibleActorIcons.clear();
    mVisibleActorIcons.freeBuffer();
    mFocusedActorIcons.clear();
    mFocusedActorIcons.freeBuffer();

    for (MapMarkerMapStamp **it = mMapStampMarkers.data(), **end = mMapStampMarkers.dataEnd();
         it != end; ++it)
        delete *it;
    mMapStampMarkers.clear();
    mMapStampMarkers.freeBuffer();
    mPlacedStampMarkers.clear();
    mPlacedStampMarkers.freeBuffer();
    mFirstStampMarker = nullptr;

    for (MapMarkerMapPin **it = mMapPinMarkers.data(), **end = mMapPinMarkers.dataEnd(); it != end;
         ++it)
        delete *it;
    mMapPinMarkers.clear();
    mMapPinMarkers.freeBuffer();
    mPlacedPinMarkers.clear();
    mPlacedPinMarkers.freeBuffer();
    mFirstMapPinMarker = nullptr;
    mDlcWarpMarker = nullptr;

    mPlacedMarkers.clear();
    mPlacedMarkers.freeBuffer();
    mNumMapIcons = 0;
}

void MapAppDataMgr::resetMapIconActorsAndLists() {
    updateActivatedTowerMask();

    mPrevDrcAppFlag = mDrcAppFlag;
    mDrcAppFlag = true;

    for (auto it = mGuardianMarkers.begin(), end = mGuardianMarkers.end(); it != end; ++it) {
        auto& link = it->mLink;
        if (link.hasProc())
            link.reset();
        it->mObject = nullptr;
        it->mGuardianState = 0;
        it->mAreaId = -1;
    }

    mVisibleActorIcons.clear();
    mFocusedActorIcons.clear();

    resetDurationTimerToEnd(&mMarkerPlacedFocusTimer);
    mMarkerPlacedFocusActive = false;
    mIsMapReady = true;
    sIsSecondTowerActivatedWithoutSensor = false;
}

bool MapAppDataMgr::isMapScrollEnabledMaybe() const {
    return true;
}

void MapAppDataMgr::cancelMarkerPlacedFocus() {
    resetDurationTimerToEnd(&mMarkerPlacedFocusTimer);
    mMarkerPlacedFocusActive = false;
}

void MapAppDataMgr::clearMapIconFlags() {
    if (mPlayerIcon)
        mPlayerIcon->mAreaId = -1;

    for (MapMarkerGuardian& marker : mGuardianMarkers)
        marker.mFlags &= ~0x777fu;

    mVisibleActorIcons.clear();
    mFocusedActorIcons.clear();

    mIsMapReady = false;
    sIsSecondTowerActivatedWithoutSensor = false;
}

// NON_MATCHING: same player area update and Guardian visibility refresh; the original walks the
// Guardian list with an end pointer while this build lowers the walk to a byte countdown, so the
// instruction selection for the loop differs.
void MapAppDataMgr::updateIconTowerAreas() {
    if (MapMarkerPlayer* player_icon = mPlayerIcon) {
        player_icon->mPrevAreaId = player_icon->mAreaId;
        player_icon->mAreaId = ksys::eco::Ecosystem::instance()->getMapTowerArea(
            player_icon->mPos.x, player_icon->mPos.z);
    }

    if (Manager::instance()->mState == 5) {
        mCriticalSection.lock();
        for (MapMarkerGuardian& marker : mGuardianMarkers)
            marker.refreshVisibilityOnFlagChange();
        mCriticalSection.unlock();
    }
}

// NON_MATCHING: same timer setup; clang keeps the timer and demo type addresses in different
// registers than the original, so the instruction schedule and the function size differ slightly.
void MapAppDataMgr::resetMapDemoStep() {
    mMapDemoStep = 0;

    f32 duration = 0.0f;
    if (getMapDemoType() != 6) {
        const u16 type = getMapDemoType();
        if (static_cast<u32>(mMapDemoStep) < mDemoSequences[type].mSteps.size())
            duration = mDemoSequences[type].mSteps[mMapDemoStep].mDuration;
    }

    initDurationTimerSeconds(&mMapDemoStepTimer, duration);
}

void MapAppDataMgr::getSheikSensorSlot0ActorName(sead::FixedSafeString<64>* out) const {
    const char* name;
    ksys::gdt::getFlag_ActorName_SeakSensor_Slot0(&name);
    out->copy(name);
}

// NON_MATCHING: same placement actor binding and Sheik sensor cleanup; clang keeps the Guardian
// marker pointer in a callee-saved register instead of reloading it from the marker list, orders
// the field stores differently and folds part of the loop bound test, so the instruction schedule
// differs.
void MapAppDataMgr::bindPlacementActorIcons() {
    auto* placement_mgr = ksys::map::PlacementMgr::instance();
    if (!placement_mgr)
        return;

    auto* placement_actors = placement_mgr->mPlacementActors;

    placement_actors->mLock.readLock();
    mCriticalSection.lock();

    s32 marker_index = 0;
    for (s32 group = 0; group < placement_actors->getNumGroups(); ++group) {
        const s32 num_objs = placement_actors->getNumObjs(group);
        if (num_objs < 1 || marker_index > 0x95)
            continue;

        s32 obj_index = 0;
        while (marker_index < mGuardianMarkers.size() && mGuardianMarkers[marker_index]) {
            ksys::map::Object* obj = placement_actors->getObj(group, obj_index);
            if (obj) {
                const char* profile;
                if (ksys::act::InfoData::instance()->getActorProfile(&profile,
                                                                     obj->getUnitConfigName()) &&
                    sGuardianProfileName == profile) {
                    MapMarkerGuardian* marker = mGuardianMarkers[marker_index];
                    marker->mAreaId = ksys::eco::Ecosystem::instance()->getMapTowerArea(
                        obj->getTranslate().x, obj->getTranslate().z);

                    auto& link = marker->mLink;
                    ksys::act::Actor* actor = obj->tryGetActor(false);
                    if (actor) {
                        if (link.hasProc())
                            link.reset();
                        link.acquire(actor, false);
                    } else if (link.hasProc()) {
                        link.reset();
                    }

                    marker->mObject = obj;
                    marker->mGuardianState = 0;
                    ++marker_index;
                }
            }

            ++obj_index;
            if (obj_index >= num_objs || marker_index > 0x95)
                break;
        }
    }

    mCriticalSection.unlock();
    placement_actors->mLock.readUnlock();

    if (RadarMgr::instance()) {
        if (mSheikSensorSearchMode == 1) {
            sead::FixedSafeString<64> name;
            getSheikSensorSlot0ActorName(&name);
            if (name.isEmpty()) {
                RadarMgr::instance()->setSearchTargetName("");
                mSheikSensorSearchEnabled = false;
                mPrevSheikSensorSearchEnabled = false;
                ksys::gdt::resetFlag_ActorName_SeakSensor_Slot0();
                ksys::gdt::setFlag_App_SeakSensor_SearchMode(2);
                if (auto* screen = sead::DynamicCast<ScreenMainScreen>(
                        eui::ScreenMgr::instance()->getScreen(0x25)))
                    screen->onSheikSensorTargetCleared();
            } else {
                RadarMgr::instance()->setSearchTargetName(name);
            }
        } else if (mSheikSensorSearchMode == 0) {
            RadarMgr::instance()->setSearchTargetName("");
        }
    }
}

}  // namespace uking::ui
