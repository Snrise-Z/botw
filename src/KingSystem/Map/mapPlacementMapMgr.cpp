#include "KingSystem/Map/mapPlacementMapMgr.h"

#include <filedevice/seadPath.h>
#include <math/seadMatrix.h>
#include <nn/os.h>
#include <prim/seadEndian.h>
#include <prim/seadSafeString.h>
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actFarActorMerge.h"
#include "KingSystem/Graphics/gfxForestRenderer.h"
#include "KingSystem/Graphics/gfxForestRendererFileEntry.h"
#include "KingSystem/Graphics/gfxForestRendererFileHeader.h"
#include "KingSystem/Graphics/gfxForestRendererFileItem.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMap.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Map/mapProperties.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resPlacement.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/StagePreActorCache.h"

namespace ksys::map {

PlacementMapMgr* sPlacementMapMgr = nullptr;

namespace {

// Loads and parses the forest renderer file associated with a map, then feeds every entry to the
// caller-provided callback.
template <typename Callback>
void loadForestRendererFile(sead::Heap* heap, const sead::SafeString& mubin_path,
                            Callback callback) {
    if (mubin_path.findIndex("Distance") != -1 || mubin_path.isEmpty())
        return;

    sead::FixedSafeString<64> path;
    path.copy(mubin_path, mubin_path.findIndex("."));
    path.append("_TeraTree.blwp");

    res::ResourceMgrTask::DirectLoadArg load_arg{};
    load_arg.req.mRequester = "PlacementMapMgr";
    load_arg.req.mIsOnDemandLoad = true;
    load_arg.req.mPath = path;
    if (aoc::Manager::instance())
        aoc::Manager::instance()->getFileDeviceForMap(&load_arg.req.mAocFileDevice,
                                                      &load_arg.req.mPackHandle, path);
    load_arg.heap = heap;

    auto* resource =
        sead::DynamicCast<sead::DirectResource>(res::ResourceMgrTask::instance()->load(load_arg));

    auto* data = reinterpret_cast<gfx::ForestRendererFileHeader*>(resource->getRawData());
    gfx::ForestRendererFileHeader* header = nullptr;
    if (data->magic[0] == 'P' && data->magic[1] == 'r' && data->magic[2] == 'O' &&
        data->magic[3] == 'D' && data->version == 1 && data->flag == 0)
        header = data;

    if (header->endian != 1) {
        header->endian = sead::Endian::swapU32(header->endian);
        header->data_size = sead::Endian::swapU32(header->data_size);
        u32* word = &header->data;
        u32* end = word + header->data_size / sizeof(u32);
        for (; word < end; ++word)
            *word = sead::Endian::swapU32(*word);
    }

    if (header->num_entries != 0) {
        auto* entry = reinterpret_cast<gfx::ForestRendererFileEntry*>(header + 1);
        for (u32 i = 0; i < header->num_entries; ++i) {
            const char* name_table = nullptr;
            if (header->name_table_offset != 0)
                name_table = reinterpret_cast<const char*>(header) + header->name_table_offset;
            const char* name = name_table + entry->name_offset;

            auto* item = reinterpret_cast<gfx::ForestRendererFileItem*>(entry + 1);
            for (u32 j = 0; j < entry->num_items; ++j, ++item)
                callback(sead::SafeString(name), item->pos_a, item->pos_b, item->distance);

            entry = reinterpret_cast<gfx::ForestRendererFileEntry*>(
                reinterpret_cast<u8*>(entry) + entry->size + sizeof(gfx::ForestRendererFileEntry));
        }
    }

    delete resource;
}

}  // namespace

// NON_MATCHING: the generated instruction sequence is identical, but this build allocates
// temporary values to different registers and stack slots than the original, and the original
// contains a redundant copy of the last loop body.
PlacementMapMgr::PlacementMapMgr(sead::Heap* heap, MapProperties* map_props, PlacementActors* pa,
                                 Placement18* p18) {
    mMapProps = map_props;
    mMapsDirty = false;
    mMapArray.mPa = pa;
    mMapArray.mPlacement = nullptr;

    mIsShrineOrDivineBeast = map_props->getType() == 1 || map_props->getType() == 2;
    mIsShrine = map_props->getType() == 1;

    const s32 num_dynamic_maps = map_props->isOpenWorld();
    const s32 num_maps = num_dynamic_maps + 0x90;
    mMaps.tryAllocBuffer(num_maps, heap);

    mMapArray.mMaps.allocBuffer(mMaps.size(), heap);
    mMapArray.mPtrs.allocBuffer(mMaps.size(), heap);

    for (s32 i = 0; i < mMaps.size(); ++i) {
        auto& map = mMaps[i];
        map.mPa = pa;
        map.mMgr = this;
        map.mP18 = p18;
    }

    for (s32 i = 0; i < 0x50; ++i) {
        auto& map = mMaps[i];
        const s32 column = i / 8;
        const s32 row = i % 8;

        sead::FixedSafeString<128> mubin_path;
        if (!placement::getMubinPath(map_props, &mubin_path, column, row)) {
            map.mMapKind = 0;
            map.mIdx = i;
            map.mCol = column;
            map.mRow = row;
            map.mMubinPath = sead::SafeString::cEmptyString;
            map.mFolderAndFile = sead::SafeString::cEmptyString;
            map.mOpenWorldMapIdx = -1;
            map.mSkipLoadStaticMap = false;
        } else {
            sead::FixedSafeString<32> map_type;
            sead::FixedSafeString<64> file_name;
            sead::FixedSafeString<64> base_name;
            sead::FixedSafeString<128> folder;
            map_props->getMapType(map_type);
            map_props->getMapFileName(file_name, column, row);
            sead::Path::getFileName(&base_name, file_name);
            folder.format("%s/%s", map_type.cstr(), base_name.cstr());
            map.mMapKind = 0;
            map.mIdx = i;
            map.mCol = column;
            map.mRow = row;
            map.mMubinPath = mubin_path;
            map.mFolderAndFile = folder;
            map.mOpenWorldMapIdx = -1;
            map.mSkipLoadStaticMap = false;
        }
    }

    // 0x50 static map entries (one per map square), the stage's dynamic maps, and finally
    // 0x40 spare entries that are only used for dynamically loaded physics maps.
    mNumStaticMaps = 0x50;
    s32 idx = 0x50;
    for (s32 i = 0; i < map_props->isOpenWorld(); ++i, ++idx) {
        auto& map = mMaps[idx];

        sead::FixedSafeString<64> mubin_path;
        sead::FixedSafeString<32> prefix;
        sead::FixedSafeString<32> suffix;
        sead::FixedSafeString<128> physics_path;

        map_props->getMubinPath(mubin_path, i);
        map_props->getPrefix(prefix, i);
        map_props->getSuffix(suffix, i);
        physics_path.format("Physics/StaticCompound/%s/%s", prefix.cstr(), suffix.cstr());

        const s32 value = map_props->getMapKind(i);
        const bool flag = map_props->shouldSkipLoadStaticMap(i);
        map.init(idx, value, 0xff, 0xff, mubin_path, physics_path, i, flag);

        sead::Matrix34f matrix;
        map_props->getSomeMatrix(matrix, i);
        map.mMat = matrix;
    }
    mNumMaps = idx;

    for (s32 i = 0; i < 0x40; ++i, ++idx) {
        auto& map = mMaps[idx];
        map.mMapKind = 3;
        map.mIdx = idx;
        map.mCol = -1;
        map.mRow = -1;
        map.mMubinPath = "";
        map.mFolderAndFile = "";
        map.mOpenWorldMapIdx = i;
        map.mSkipLoadStaticMap = true;
    }

    mFarActorMerge = new (heap) act::FarActorMerge();

    // Route-point scratch buffer: 0x80 entries of 0x38 bytes.
    auto* route_points = new (heap, std::nothrow) u8[0x80 * 0x38];
    if (route_points != nullptr) {
        mMapArray.mRoutePointCapacity = 0x80;
        mMapArray.mRoutePointBuffer = route_points;
    }

    mMapArray.mP18 = p18;
    mNeedLoadDynMap = 0;
    mNeedLoadDynMapPhysics = 0;
}

// NON_MATCHING: the two builds perform the same operations, but this build assigns temporaries to
// different registers and stack slots than the original and folds a few loop-bound checks and
// load/store forms differently, so the stack frame size and instruction order differ.
void PlacementMapMgr::initForestRendererFiles(sead::Heap* heap) {
    if (StagePreActorCache::instance()->getForestRenderer()->getState() > 4)
        return;

    const bool is_main_field = StageInfo::getCurrentMapType() == "MainField";
    const bool is_title_menu = StageInfo::getCurrentMapType() == "TitleMenu";
    const bool is_main_field_dungeon = StageInfo::getCurrentMapType() == "MainFieldDungeon";
    if (!is_main_field && !is_title_menu && !is_main_field_dungeon)
        return;

    StagePreActorCache::instance()->getForestRenderer()->resetTreeCounters();

    for (s32 i = 0; i < mMaps.size(); ++i) {
        loadForestRendererFile(heap, mMaps[i].mMubinPath,
                               [](const sead::SafeString& name, const sead::Vector3f& pos_a,
                                  const sead::Vector3f& pos_b, f32 distance) {
                                   StagePreActorCache::instance()->getForestRenderer()->countTree(
                                       name, pos_a, pos_b, distance);
                               });
    }

    StagePreActorCache::instance()->getForestRenderer()->finalizeTreeCounts();
    StagePreActorCache::instance()->getForestRenderer()->allocateTreeVertices();

    for (s32 i = 0; i < mMaps.size(); ++i) {
        loadForestRendererFile(heap, mMaps[i].mMubinPath,
                               [](const sead::SafeString& name, const sead::Vector3f& pos_a,
                                  const sead::Vector3f& pos_b, f32 distance) {
                                   StagePreActorCache::instance()->getForestRenderer()->placeTree(
                                       name, pos_a, pos_b, distance, 0.0f);
                               });
    }

    StagePreActorCache::instance()->getForestRenderer()->finishTreeSetup();
}

PlacementMapMgr::~PlacementMapMgr() {
    removeInnerData();
    mMaps.freeBuffer();
    mMapArray.mMaps.freeBuffer();
    mMapArray.mPtrs.freeBuffer();

    if (mMapArray.mRoutePointBuffer != nullptr) {
        delete[] static_cast<u8*>(mMapArray.mRoutePointBuffer);
        mMapArray.mRoutePointBuffer = nullptr;
        mMapArray.mRoutePointCapacity = 0;
    }

    delete mFarActorMerge;
}

void PlacementMapMgr::removeInnerData() {
    for (s32 i = 0; i < mMaps.size(); ++i) {
        mMaps[i].cleanupPhysics();
        if (mMaps[i].mDynamicGroupIdx >= 0)
            mMaps[i].unload();
    }

    mFarActorMerge->cleanup();
    mNeedLoadDynMap = 0;
    mNeedLoadDynMapPhysics = 0;
}

PlacementMap& PlacementMapMgr::getMap(s32 idx) {
    return mMaps[idx];
}

void PlacementMapMgr::initStaticMaps(sead::Heap* heap) {
    loadStaticMaps_();
    parseStaticMaps_(heap);

    sead::FixedSafeString<64> map_type;
    mMapProps->getMapType(map_type);
    mFarActorMerge->setMapType(map_type, heap);
}

// NON_MATCHING: the generated instruction sequence performs the same operations, but this build
// hoists the placement table's entry count and string offsets into registers instead of reloading
// them every iteration, and assigns the temporary strings to different stack slots.
void PlacementMapMgr::loadStaticMaps_() {
    nn::os::GetSystemTick();

    {
        sead::FixedSafeString<128> path;
        sead::FixedSafeString<64> map_type;
        mMapProps->getMapType(map_type);
        path.format("Placement/%s.bplacement", map_type.cstr());
    }

    for (s32 i = 0; i < mMaps.size(); ++i) {
        auto& map = mMaps[i];
        if (map.mStaticMapLoaded)
            continue;

        bool found = false;
        if (mMapArray.mPlacement != nullptr) {
            const auto* table = static_cast<const u8*>(mMapArray.mPlacement->mUnknown1);
            const auto* entries = static_cast<const u8*>(mMapArray.mPlacement->mUnknown2);
            const s32 num_entries = *reinterpret_cast<const s8*>(table + 8);
            const s32 name_table_offset = *reinterpret_cast<const s32*>(table + 0xc);
            for (s32 j = 0; j < num_entries; ++j) {
                const u32 name_offset = *reinterpret_cast<const u32*>(entries + j * 8 + 4);
                const char* name =
                    reinterpret_cast<const char*>(table + name_table_offset + name_offset);
                if (map.mMubinPath == sead::SafeString(name)) {
                    found = true;
                    break;
                }
            }
        }

        if (!found)
            map.loadStaticMap_(false);
    }
}

// NON_MATCHING: same operations as the original, but this build caches the placement table
// fields and keeps the heap in a different register, so the loop body and stack frame differ.
void PlacementMapMgr::parseStaticMaps_(sead::Heap* heap) {
    nn::os::GetSystemTick();

    for (s32 i = 0; i < mMaps.size(); ++i) {
        auto& map = mMaps[i];
        if (map.mStaticMapLoaded)
            continue;

        u8* data = nullptr;
        if (mMapArray.mPlacement != nullptr) {
            const auto* table = static_cast<const u8*>(mMapArray.mPlacement->mUnknown1);
            const auto* entries = static_cast<const u8*>(mMapArray.mPlacement->mUnknown2);
            const s32 num_entries = *reinterpret_cast<const s8*>(table + 8);
            const s32 name_table_offset = *reinterpret_cast<const s32*>(table + 0xc);
            for (s32 j = 0; j < num_entries; ++j) {
                const u32 name_offset = *reinterpret_cast<const u32*>(entries + j * 8 + 4);
                const char* name =
                    reinterpret_cast<const char*>(table + name_table_offset + name_offset);
                if (map.mMubinPath == sead::SafeString(name)) {
                    const u32 data_offset = *reinterpret_cast<const u32*>(entries + j * 8);
                    data = const_cast<u8*>(table + data_offset);
                    break;
                }
            }
        }

        if (data == nullptr) {
            sead::FixedSafeString<128> path;
            sead::FixedSafeString<64> map_type;
            mMapProps->getMapType(map_type);
            path.format("Placement/%s.bplacement", map_type.cstr());
        }

        map.parseStaticMap_(heap, data);
    }

    if (mMapArray.mP18 != nullptr)
        mMapArray.mP18->x(heap);
}

// NON_MATCHING: the sort performs the same passes as the original, but this build allocates the
// loop counters and the map pointers to different registers and reorders some of the arithmetic.
void PlacementMapMgr::updateMapArrayPtrsForPosition(s32 column, s32 row) {
    const s32 target_column = mIsShrineOrDivineBeast ? 5 : column;
    const s32 target_row = mIsShrineOrDivineBeast ? 4 : row;

    mMapArray.mMaps.clear();

    for (s32 c = 0; c < 10; ++c) {
        for (s32 r = 0; r < 8; ++r) {
            auto& map = mMaps[c * 8 + r];
            map.mDistanceToCurrentMapUnit = sead::Mathi::max(sead::Mathi::abs(target_column - c),
                                                             sead::Mathi::abs(target_row - r));
            mMapArray.mMaps.pushBack(&map);
        }
    }

    const s32 num_dynamic_maps = mMapProps->isOpenWorld();
    for (s32 i = 0; i < num_dynamic_maps; ++i) {
        auto& map = mMaps[mNumStaticMaps + i];
        map.mDistanceToCurrentMapUnit = mMapProps->getMapKind(i) == 1 ? 1 : -1;
        mMapArray.mMaps.pushBack(&map);
    }

    PlacementMap** maps = mMapArray.mMaps.dataBegin();
    const s32 num_maps = mMapArray.mMaps.size();
    if (num_maps <= 1)
        return;

    // Bubble the maps around so that the array is ordered by distance using passes in both
    // directions; the bounds move inward every time a pair gets swapped.
    s32 lower = 0;
    s32 upper = 0;
    s32 bound = num_maps - 1;
    s32 start = 0;
    bool forward = true;
    while (true) {
        if (forward) {
            s32 steps = 0;
            while (start + steps < bound) {
                if (maps[start + steps]->mDistanceToCurrentMapUnit <=
                    maps[start + steps + 1]->mDistanceToCurrentMapUnit) {
                    ++steps;
                    continue;
                }

                PlacementMap* tmp = maps[start + steps];
                maps[start + steps] = maps[start + steps + 1];
                maps[start + steps + 1] = tmp;

                start = start + steps + 1;
                upper = start - 1;
                steps = 0;
            }

            if (lower == upper)
                return;

            bound = lower;
            lower = upper;
            start = upper;
            forward = false;
        } else {
            s32 steps = 0;
            while (start - steps > bound) {
                if (maps[start - steps]->mDistanceToCurrentMapUnit >=
                    maps[start - steps - 1]->mDistanceToCurrentMapUnit) {
                    ++steps;
                    continue;
                }

                PlacementMap* tmp = maps[start - steps];
                maps[start - steps] = maps[start - steps - 1];
                maps[start - steps - 1] = tmp;

                start = start - steps - 1;
                lower = start + 1;
                steps = 0;
            }

            if (lower == upper)
                return;

            bound = upper;
            upper = lower;
            start = lower;
            forward = true;
        }
    }
}

void PlacementMapMgr::unloadMapsThatAreTooFar() {
    for (s32 i = 0; i < mMapArray.mMaps.size(); ++i) {
        auto* map = mMapArray.mMaps[i];
        if (map->mDistanceToCurrentMapUnit >= 2 && map->mDynamicGroupIdx >= 0) {
            map->unload();
            map->mInitStatus = PlacementMap::InitStatus::StaticLoaded;
        }
    }
}

// NON_MATCHING: the operations are identical, but this build hoists the two float conversions to
// the top of the function instead of interleaving them with the constant loads.
void PlacementMapMgr::updateNeedLoadDynMapCounts(s32 x, s32 z) {
    const f32 fx = x;
    const f32 fz = z;
    s32 need_load = 0;
    s32 need_load_physics = 0;

    for (s32 i = 0; i < mMapArray.mMaps.size(); ++i) {
        auto* map = mMapArray.mMaps[i];
        if (map->mFolderAndFile.findIndex("_DistanceView") != -1)
            continue;
        if (map->mMubinPath.isEmpty())
            continue;
        if (map->mDistanceToCurrentMapUnit > 1)
            continue;

        if (map->mInitStatus < PlacementMap::InitStatus::DynamicLoaded)
            ++need_load;
        if (map->mInitStatus != PlacementMap::InitStatus::DynamicLoaded)
            continue;

        for (s32 j = 0; j < 4; ++j) {
            if (map->isPositionInStaticCompoundRange(j, fx, fz)) {
                if (map->mRes[j].mStatus < PlacementMap::HkscRes::Status::Parsed)
                    ++need_load_physics;
            }
        }
    }

    mNeedLoadDynMap = need_load;
    mNeedLoadDynMapPhysics = need_load_physics;
}

// NON_MATCHING: the operations are identical, but this build folds the fixed shrine/Divine Beast
// grid coordinates into a constant index and schedules the bounds/division checks differently.
bool PlacementMapMgr::isDynamicLoadedAtPosition(const sead::Vector3f& pos, bool fallback) {
    s32 column = 5;
    s32 row = 4;
    if (mMapProps->getType() != 1 && mMapProps->getType() != 2) {
        const s32 x = static_cast<s32>(pos.x) + 5000;
        const s32 z = static_cast<s32>(pos.z) + 4000;
        if (z > 7999 || x > 9999)
            return fallback;

        column = x / 1000;
        row = z / 1000;
        if (column < 0 || row < 0)
            return fallback;
    }

    return mMaps[row + column * 8].isDynamicLoaded(pos);
}

// NON_MATCHING: the same per-map cleanup/load state machine as the original, but this build
// folds the two "mInitStatus is 4 or 5" comparisons into one masked test and reorders several
// blocks, so registers and basic block order differ.
void PlacementMapMgr::updateDynamicMaps(f32 x, f32 z, s32 column, s32 row, PlacementTree* tree) {
    bool loaded = false;

    for (s32 pass = 0; pass < 2; ++pass) {
        for (s32 i = 0; i < mMapArray.mMaps.size(); ++i) {
            auto* map = mMapArray.mMaps[i];
            if (map->mFolderAndFile.findIndex("_DistanceView") != -1)
                continue;

            if (map->mInitStatus == PlacementMap::InitStatus::DynamicUnloadStarted ||
                map->mInitStatus == PlacementMap::InitStatus::DynamicUnloaded ||
                map->mDistanceToCurrentMapUnit > 1) {
                if (pass != 0)
                    continue;

                s32 changed = 0;
                for (s32 j = 0; j < 4; ++j) {
                    PlacementMap::HkscRes::Status status;
                    switch (map->mRes[j].mStatus) {
                    case PlacementMap::HkscRes::Status::Loading:
                        map->unloadHksc(j);
                        status = PlacementMap::HkscRes::Status::Unloaded;
                        break;
                    case PlacementMap::HkscRes::Status::Parsed:
                        map->mRes[j].mStatus = PlacementMap::HkscRes::Status::Removed;
                        map->clearStaticCompoundActorId(j);
                        status = PlacementMap::HkscRes::Status::Unloaded;
                        break;
                    case PlacementMap::HkscRes::Status::InWorld:
                        status = PlacementMap::HkscRes::Status::Unloading;
                        break;
                    case PlacementMap::HkscRes::Status::Removed:
                        map->clearStaticCompoundActorId(j);
                        status = PlacementMap::HkscRes::Status::Unloaded;
                        break;
                    default:
                        continue;
                    }
                    map->mRes[j].mStatus = status;
                    changed |= static_cast<s32>(status);
                }
                if (changed != 0)
                    continue;

                if (map->mInitStatus == PlacementMap::InitStatus::DynamicLoadStarted) {
                    map->resetDynamic();
                    map->mInitStatus = PlacementMap::InitStatus::StaticLoaded;
                } else if (map->mInitStatus == PlacementMap::InitStatus::DynamicUnloaded) {
                    map->unload();
                    map->mInitStatus = PlacementMap::InitStatus::StaticLoaded;
                } else if (map->mInitStatus == PlacementMap::InitStatus::DynamicLoaded) {
                    if (!map->checkDynamicGroupActorsSpawned())
                        continue;
                    map->clearDynamicGroupStaticCompoundRequests();
                    PlacementMgr::instance()->auto16();
                    map->mInitStatus = PlacementMap::InitStatus::DynamicUnloadStarted;
                }
                continue;
            }

            if (pass != 1)
                continue;

            bool update_resources = false;
            if (map->mInitStatus == PlacementMap::InitStatus::StaticLoaded) {
                if (map->loadDynamicMap()) {
                    map->mInitStatus = PlacementMap::InitStatus::DynamicLoadStarted;
                } else if (map->mInitStatus != PlacementMap::InitStatus::DynamicLoadStarted) {
                    update_resources = map->mInitStatus == PlacementMap::InitStatus::DynamicLoaded;
                    if (!update_resources)
                        continue;
                }
            } else if (map->mInitStatus != PlacementMap::InitStatus::DynamicLoadStarted) {
                update_resources = map->mInitStatus == PlacementMap::InitStatus::DynamicLoaded;
                if (!update_resources)
                    continue;
            }

            if (!update_resources) {
                const auto result = map->parseDynamicMap();
                if (result == PlacementMap::MapObjStatus::Loading) {
                    PlacementMgr::instance()->mFlags.set(PlacementMgr::MgrFlag::NeedsTreeRebuild);
                    map->mInitStatus = PlacementMap::InitStatus::DynamicLoaded;
                    loaded = true;
                } else if (result == PlacementMap::MapObjStatus::Ready) {
                    map->mInitStatus = PlacementMap::InitStatus::StaticLoaded;
                    continue;
                } else if (map->mInitStatus != PlacementMap::InitStatus::DynamicLoaded) {
                    continue;
                }
            }

            for (s32 j = 0; j < 4; ++j) {
                bool do_x2 = false;
                bool do_clear = false;
                auto status = map->mRes[j].mStatus;

                if (map->isPositionInStaticCompoundRange(j, x, z)) {
                    if (status == PlacementMap::HkscRes::Status::Unloaded) {
                        const bool flag = (PlacementMgr::instance()->mAutoGenMUFlags & 1) != 0;
                        if (map->loadStaticCompound(j, flag, false)) {
                            map->mRes[j].mStatus = PlacementMap::HkscRes::Status::Loading;
                            do_x2 = true;
                        } else {
                            status = map->mRes[j].mStatus;
                            if (status == PlacementMap::HkscRes::Status::Loading)
                                do_x2 = true;
                            else if (status == PlacementMap::HkscRes::Status::Removed)
                                do_clear = true;
                        }
                    } else if (status == PlacementMap::HkscRes::Status::Loading) {
                        do_x2 = true;
                    } else if (status == PlacementMap::HkscRes::Status::Removed) {
                        do_clear = true;
                    }
                } else {
                    if (status == PlacementMap::HkscRes::Status::InWorld) {
                        map->mRes[j].mStatus = PlacementMap::HkscRes::Status::Unloading;
                    } else if (status == PlacementMap::HkscRes::Status::Parsed) {
                        map->mRes[j].mStatus = PlacementMap::HkscRes::Status::Removed;
                        do_clear = true;
                    } else if (status == PlacementMap::HkscRes::Status::Loading) {
                        map->unloadHksc(j);
                        map->mRes[j].mStatus = PlacementMap::HkscRes::Status::Unloaded;
                    } else if (status == PlacementMap::HkscRes::Status::Removed) {
                        do_clear = true;
                    }
                }

                if (do_x2) {
                    const auto result = map->parseStaticCompound(j);
                    if (result == PlacementMap::MapObjStatus::Loading)
                        map->mRes[j].mStatus = PlacementMap::HkscRes::Status::Parsed;
                    else if (result == PlacementMap::MapObjStatus::Ready)
                        map->mRes[j].mStatus = PlacementMap::HkscRes::Status::Unloaded;
                    else if (map->mRes[j].mStatus == PlacementMap::HkscRes::Status::Removed)
                        do_clear = true;
                }

                if (do_clear) {
                    if (map->clearStaticCompoundActorId(j))
                        map->mRes[j].mStatus = PlacementMap::HkscRes::Status::Unloaded;
                }
            }
        }
    }

    if (loaded)
        mMapArray.mPa->rebuildTree(tree);
    mMapsDirty = false;
}

}  // namespace ksys::map
