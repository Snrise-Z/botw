#include "Game/AutoPlacement/MapStaticLoadMgr.h"

#include <prim/seadSafeString.h>
#include <resource/seadResource.h>
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/Resource/resLoadRequest.h"

namespace uking {

const sead::SafeString* MapStaticLoadMgr::sMapNames;
s32 MapStaticLoadMgr::sNumMapNames;
MapStaticLoadMgr::MubinEntry* MapStaticLoadMgr::sMubins;
bool MapStaticLoadMgr::sSkipFlag;
void (*MapStaticLoadMgr::sClearSkipFlag)();
void (*MapStaticLoadMgr::sLoadUiStaticInfo)();

void MapStaticLoadMgr::loadStaticFiles(const sead::SafeString* map_names, s32 num_map_names,
                                       sead::Heap* heap, void (*clear_skip_flag)(),
                                       void (*load_ui_static_info)()) {
    sMapNames = map_names;
    sNumMapNames = num_map_names;
    sClearSkipFlag = clear_skip_flag;
    sLoadUiStaticInfo = load_ui_static_info;

    sMubins = new (heap) MubinEntry[num_map_names];

    requestStaticMubinLoads();
}

void MapStaticLoadMgr::requestStaticMubinLoads() {
    if (sSkipFlag)
        return;

    for (s32 i = 0; i < sNumMapNames; i++) {
        sMubins[i].mMapName.copy(sMapNames[i]);

        ksys::res::LoadRequest arg;
        arg.mRequester = "MapStaticLoadMgr";
        arg.mIsOnDemandLoad = true;
        arg.mDeferUnload = false;

        sead::FixedSafeString<64> path;
        path.format("Map/%s/Static.mubin", sMapNames[i].cstr());

        if (ksys::aoc::Manager::instance()) {
            arg.mAocFileDevice = ksys::aoc::Manager::instance()->getFileDeviceForMapFile(path);
        }

        if ((ksys::aoc::Manager::instance() && ksys::aoc::Manager::instance()->getVersion() != 0) ||
            !ksys::aoc::Manager::isAocField(sMapNames[i])) {
            sead::DynamicCast<sead::DirectResource>(sMubins[i].mHandle.load(path, &arg));
        }
    }
}

ksys::res::Handle* MapStaticLoadMgr::getMapStaticMubin(const sead::SafeString& map_name) {
    for (s32 i = 0; i < sNumMapNames; i++) {
        if (sMubins[i].mMapName == map_name)
            return &sMubins[i].mHandle;
    }

    return nullptr;
}

}  // namespace uking
