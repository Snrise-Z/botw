#include "Game/Scene/PlayerSavePosInfo.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Scene/SceneMgr.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking {

// NON_MATCHING: Codegen differences only. The saved yaw is kept in a register instead of being
// spilled to a stack slot, and the map lookup flag is materialised in a register instead of being
// branched on directly. The logic is identical.
void PlayerSavePosInfo::get(sead::FixedSafeString<32>& map_type,
                            sead::FixedSafeString<32>& map_name, bool is_aoc) {
    const char* map_type_str;
    ksys::gdt::getFlag_PlayerSavePosMapType(&map_type_str);
    map_type.copy(map_type_str);

    const char* map_name_str;
    ksys::gdt::getFlag_PlayerSavePosMapName(&map_name_str);
    map_name.copy(map_name_str);

    sead::Vector3f pos;
    ksys::gdt::getFlag_PlayerSavePos(&pos);
    const f32 angle = ksys::gdt::getFlag_PlayerSavePosAngleYDegree();
    const bool aoc = is_aoc & 1;

    // MainField positions that are far from the origin are resolved to a grid cell.
    bool use_map_pos;
    if (map_type == "MainField" &&
        (sead::Mathf::abs(pos.x) >= 5000.0f || sead::Mathf::abs(pos.z) >= 4000.0f)) {
        use_map_pos = true;
    } else {
        // DLC maps also use grid cell names.
        auto* aoc_mgr = ksys::aoc::Manager::instance();
        if (aoc_mgr != nullptr && aoc_mgr->getVersion() != 0)
            use_map_pos = false;
        else
            use_map_pos = ksys::aoc::Manager::isAocMap(map_type, map_name);
    }

    if (use_map_pos) {
        if (SceneMgr::instance()) {
            sead::Vector3f map_pos;
            if (SceneMgr::instance()->getMapPosition("StartPoint_Start", &map_pos, "MainField",
                                                     nullptr)) {
                map_type.copy("MainField");

                const s32 column =
                    sead::Mathi::clamp((static_cast<s32>(map_pos.x) + 5000) / 1000, 0, 9);
                const s32 row =
                    sead::Mathi::clamp((static_cast<s32>(map_pos.z) + 4000) / 1000, 0, 7);
                map_name.format("%c-%d", 'A' + column, row + 1);

                pos = map_pos;
            }
        }
    }

    mMapName = map_name;
    mMapType = map_type;
    mPos = pos;
    mAngleYDegree = angle;
    mIsAoc = aoc;
}

}  // namespace uking
