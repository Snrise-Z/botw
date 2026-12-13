#include "Game/Scene/TerrainScene.h"

#include <heap/seadExpHeap.h>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>

#include "Game/GameConfig.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/System/OverlayArenaSystem.h"
#include "KingSystem/Terrain/terrain.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(TerrainScene)

void TerrainScene::init(sead::Heap* heap) {
    mHeap = sead::ExpHeap::create(0x1900000, "Terrain Scene", heap, 8,
                                  sead::Heap::cHeapDirection_Forward, false);
}

// NON_MATCHING: only codegen differs. Register allocation and the stack frame layout (the locals
// are placed at different offsets, and the conditional flag update is computed with the operands in
// the opposite order) differ; the loaded .tscb and the control flow are identical.
void TerrainScene::loadTscb(s32 type, const sead::SafeString& stage_name) {
    if (!mTeraSystem)
        return;

    if (GameConfig::instance()->isTerrainLoadingDisabled())
        return;

    if (auto* placement_mgr = ksys::map::PlacementMgr::instance())
        placement_mgr->mTeraSystem = mTeraSystem;

    ksys::OverlayArenaSystem::instance()->createTeraWorkHeap();

    auto* terrain = ksys::tera::Terrain::instance();
    const u32 flags = terrain->mFlags;
    if (!StageInfo::isAocField() && type != 1)
        terrain->mFlags = flags | 4;
    else
        terrain->mFlags = flags & ~4;

    sead::FixedSafeString<256> path;
    sead::FixedSafeString<64> tscb_name;
    bool is_field;
    if (type == 2 || stage_name == "MainField") {
        path.format("Terrain/A/MainField.tscb");
        tscb_name.copy("MainField");
        is_field = true;
    } else if (stage_name == "AocField") {
        path.format("Terrain/A/AocField.tscb");
        tscb_name.copy("AocField");
        is_field = true;
    } else {
        path.format("Terrain/Data/%s.tscb", stage_name.cstr());
        tscb_name.copy(stage_name);
        is_field = false;
    }

    if ((terrain->mFlags & 6) == 6) {
        if (mCurrentTscbName != tscb_name) {
            const bool had_old = !mCurrentTscbName.isEmpty();
            if (had_old) {
                ksys::res::ResourceMgrTask::instance()->clearAllCachesSynchronously(
                    terrain->mArena);
                ksys::res::ResourceMgrTask::instance()->clearAllCachesSynchronously(
                    terrain->mArena2);
            }

            mCurrentTscbName.copy(tscb_name);

            ksys::res::Handle handle;
            ksys::res::LoadRequest request;
            if (auto* aoc_mgr = ksys::aoc::Manager::instance())
                request.mAocFileDevice = aoc_mgr->getFileDeviceForTerrain(path);

            ksys::tera::Terrain::setIsField(terrain, is_field);
            handle.load(path, &request, nullptr);

            auto* res = sead::DynamicCast<sead::DirectResource>(handle.getResource());

            ksys::tera::Terrain::LoadArg load_arg;
            load_arg.name = path;
            load_arg.system = mTeraSystem;
            load_arg.flag = true;

            ksys::tera::Terrain::doLoadTscbMaybe(terrain, mHeap, res->getRawData(),
                                                 res->getRawSize(), &load_arg, true);

            if (had_old) {
                ksys::res::ResourceMgrTask::instance()->clearAllCachesSynchronously(
                    terrain->mArena);
                ksys::res::ResourceMgrTask::instance()->clearAllCachesSynchronously(
                    terrain->mArena2);
            }

            handle.requestUnload2();
        }
    }

    mTscbType = type;
    mTscbName.copy(stage_name);
}

ksys::tera::System* TerrainScene::getTeraSystem() const {
    return mTeraSystem;
}

}  // namespace uking
