#include "KingSystem/Map/mapPlacementMapMgr.h"

#include <filedevice/seadPath.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actFarActorMerge.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMap.h"
#include "KingSystem/Map/mapProperties.h"

namespace ksys::map {

// NON_MATCHING: the generated instruction sequence is identical, but this build allocates
// temporary values to different registers and stack slots than the original, and the original
// contains a redundant copy of the last loop body.
PlacementMapMgr::PlacementMapMgr(MapProperties* map_props, sead::Heap* heap, PlacementActors* pa,
                                 Placement18* p18) {
    mMapProps = map_props;
    _ca = false;
    mMapArray.mPa = pa;
    mMapArray._28 = 0;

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
            map._388 = 0;
            map.mIdx = i;
            map.mCol = column;
            map.mRow = row;
            map.mMubinPath = sead::SafeString::cEmptyString;
            map.mFolderAndFile = sead::SafeString::cEmptyString;
            map._38c = -1;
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
            map._388 = 0;
            map.mIdx = i;
            map.mCol = column;
            map.mRow = row;
            map.mMubinPath = mubin_path;
            map.mFolderAndFile = folder;
            map._38c = -1;
            map.mSkipLoadStaticMap = false;
        }
    }

    // 0x50 static map entries (one per map square), the stage's dynamic maps, and finally
    // 0x40 spare entries that are only used for dynamically loaded physics maps.
    _18 = 0x50;
    s32 idx = 0x50;
    for (s32 i = 0; i < map_props->isOpenWorld(); ++i, ++idx) {
        auto& map = mMaps[idx];

        sead::FixedSafeString<64> mubin_path;
        sead::FixedSafeString<32> prefix;
        sead::FixedSafeString<32> suffix;
        sead::FixedSafeString<128> physics_path;

        map_props->getMubinPath(mubin_path, i);
        map_props->m7(prefix, i);
        map_props->getSuffix(suffix, i);
        physics_path.format("Physics/StaticCompound/%s/%s", prefix.cstr(), suffix.cstr());

        const s32 value = map_props->m9(i);
        const bool flag = map_props->m11(i);
        map.x_7(idx, value, 0xff, 0xff, mubin_path, physics_path, i, flag);

        sead::Matrix34f matrix;
        map_props->getSomeMatrix(matrix, i);
        map.mMat = matrix;
    }
    _1c = idx;

    for (s32 i = 0; i < 0x40; ++i, ++idx) {
        auto& map = mMaps[idx];
        map._388 = 3;
        map.mIdx = idx;
        map.mCol = -1;
        map.mRow = -1;
        map.mMubinPath = "";
        map.mFolderAndFile = "";
        map._38c = i;
        map.mSkipLoadStaticMap = true;
    }

    mFarActorMerge = new (heap) act::FarActorMerge();

    // Route-point scratch buffer: 0x80 entries of 0x38 bytes.
    auto* route_points = new (heap, std::nothrow) u8[0x80 * 0x38];
    if (route_points != nullptr) {
        mMapArray._88 = 0x80;
        mMapArray._90 = route_points;
    }

    mMapArray.mP18 = p18;
    mNeedLoadDynMap = 0;
    mNeedLoadDynMapPhysics = 0;
}

}  // namespace ksys::map
