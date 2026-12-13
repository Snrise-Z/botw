#include "Game/Scene/SceneMgr.h"

#include <resource/seadResource.h>

#include "Game/AutoPlacement/MapStaticLoadMgr.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(SceneMgr)

// NON_MATCHING: the compiler drops the redundant virtual table pointer store from the empty
// virtual destructor (the object is dead afterwards), so only the pointer update is missing.
SceneMgr::~SceneMgr() {}

void SceneMgr::nullsub_2605() {}

void SceneMgr::setStageName(const sead::SafeString& stage_name) {
    mStageName.copy(stage_name);
}

// NON_MATCHING: the compiler assigns the temporary strings used for the name comparisons to
// different stack slots and uses a slightly smaller stack frame; the instruction sequence is
// otherwise identical.
bool SceneMgr::getMapPosition(const sead::SafeString& pos_name, sead::Vector3f* out,
                              const sead::SafeString& stage_name,
                              const sead::SafeString* map_name) {
    ksys::res::Handle* handle = MapStaticLoadMgr::getMapStaticMubin(stage_name);
    if (!handle || !handle->requestedLoad() || !handle->isSuccess())
        return false;

    sead::DirectResource* resource = handle->getResource();
    if (!sead::IsDerivedFrom<sead::DirectResource>(resource))
        return false;

    al::ByamlIter root(resource->getRawData());
    if (!root.isValid())
        return false;

    al::ByamlIter start_pos;
    root.tryGetIterByKey(&start_pos, "StartPos");
    if (start_pos.isValid()) {
        const s32 size = start_pos.getSize();

        al::ByamlIter entry;
        const char* name_str = nullptr;
        const char* map_str = nullptr;
        for (s32 i = 0; i < size; ++i) {
            start_pos.tryGetIterByIndex(&entry, i);
            if (!entry.isValid())
                continue;

            if (!entry.tryGetStringByKey(&name_str, "PosName"))
                continue;
            if (pos_name != name_str)
                continue;

            if (!entry.tryGetStringByKey(&map_str, "Map"))
                continue;
            if (map_name && *map_name != map_str)
                continue;

            sead::Vector3f translate;
            sead::Vector3f rotate;
            if (!al::tryGetByamlV3f(&translate, entry, "Translate"))
                continue;
            if (!al::tryGetByamlV3f(&rotate, entry, "Rotate"))
                continue;

            out[0] = translate;
            out[1] = rotate;
            return true;
        }
    }

    if (!map_name)
        return false;

    if (*map_name == "WarpIcon") {
        ksys::gdt::getFlag_WarpDLC_DestPos(out, false);
        out[1].set(0.0f, 0.0f, 0.0f);
        out[1].y = ksys::gdt::getFlag_WarpDLC_DestDegree(false);
        return true;
    }

    sead::FixedSafeString<255> path;
    path.format("Map/Project/%s/Data/%s/%s.muunt", stage_name.cstr(), map_name->cstr(),
                map_name->cstr());
    return false;
}

bool SceneMgr::findMapStaticStartPosByName(const sead::SafeString& name,
                                           sead::BufferedSafeStringBase<char>* map_name,
                                           sead::BufferedSafeStringBase<char>* pos_name) {
    ksys::res::Handle* handle = MapStaticLoadMgr::getMapStaticMubin(mStageName);
    if (!handle || !handle->requestedLoad() || !handle->isSuccess())
        return false;

    sead::DirectResource* resource = handle->getResource();
    if (!sead::IsDerivedFrom<sead::DirectResource>(resource))
        return false;

    al::ByamlIter root(resource->getRawData());
    if (!root.isValid())
        return false;

    al::ByamlIter start_pos;
    root.tryGetIterByKey(&start_pos, "StartPos");
    if (!start_pos.isValid())
        return false;

    const s32 size = start_pos.getSize();

    al::ByamlIter entry;
    const char* entry_pos_name = nullptr;
    const char* entry_map_name = nullptr;
    for (s32 i = 0; i < size; ++i) {
        start_pos.tryGetIterByIndex(&entry, i);
        if (!entry.isValid())
            continue;

        if (!entry.tryGetStringByKey(&entry_pos_name, "PosName"))
            continue;

        // "CDungeon" point names in the map data must extend the requested name by at least
        // three characters after the "CDungeon" prefix.
        const sead::SafeString entry_name(entry_pos_name);
        if (entry_name.calcLength() < name.calcLength())
            continue;
        if (entry_pos_name[8] != name[8] || entry_pos_name[9] != name[9] ||
            entry_pos_name[10] != name[10])
            continue;
        if (!entry_name.startsWith(name))
            continue;

        if (!entry.tryGetStringByKey(&entry_map_name, "Map"))
            continue;

        map_name->copy(entry_map_name);
        pos_name->copy(entry_pos_name);
        return true;
    }

    return false;
}

bool SceneMgr::makeCDungeonNameFromCurrentDungeon(sead::BufferedSafeStringBase<char>* out) {
    const sead::SafeString& current_map_name = StageInfo::getCurrentMapName();
    if (current_map_name.findIndex("Dungeon") != 0)
        return false;

    const sead::SafeString suffix(current_map_name.getPart(7));
    out->copy("CDungeon");
    out->append(suffix);
    return true;
}

void SceneMgr::setWarpDLCDestPosAndDegree(const sead::Vector3f& pos, const f32& degree) {
    ksys::gdt::setFlag_WarpDLC_DestPos(pos, true);
    ksys::gdt::setFlag_WarpDLC_DestDegree(degree, true);
}

}  // namespace uking
