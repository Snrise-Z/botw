#include "Game/Actor/Action/actionChangeSceneBase.h"

#include "Game/Scene/SceneMgr.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/StageInfo.h"

namespace uking::action {

namespace {

/// The CDungeon number suffixes for which the warp uses the "CDungeonSP" event flow.
const char* const sCDungeonNumbers[] = {
    "094", "012", "008", "100", "036", "076", "021", "078", "030", "110", "093", "020", "090",
    "089", "108", "095", "080", "024", "112", "014", "111", "101", "034", "109", "114", "097",
};

}  // namespace

ChangeSceneBase::ChangeSceneBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChangeSceneBase::~ChangeSceneBase() = default;

bool ChangeSceneBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ChangeSceneBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(*mStartType_d + 1) < 4)
        mStartType = *mStartType_d;
    else
        setFailed();
}

void ChangeSceneBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void ChangeSceneBase::loadParams_() {
    getDynamicParam(&mStartType_d, "StartType");
    getDynamicParam(&mEvflName_d, "EvflName");
    getDynamicParam(&mEntryPointName_d, "EntryPointName");
}

void ChangeSceneBase::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: codegen differences only. The compiler assigns the local SafeStrings to
// different stack slots (a larger frame), reorders the calls that set up the warp destination and
// picks different registers for the string walks; the logic is identical.
void ChangeSceneBase::initWarpEventFlow(const sead::SafeString& map_name,
                                        const sead::SafeString& pos_name) {
    if (mEvflName_d != "Demo005_1") {
        setSceneChangeEventFlow(mEvflName_d, mEntryPointName_d, 0, 0, 1);
        return;
    }

    // Prefix check (the original expands it through comparen() rather than startsWith()).
    const sead::SafeString main_field_dungeon = "MainFieldDungeon/";
    if (map_name.comparen(main_field_dungeon, main_field_dungeon.calcLength()) == 0 &&
        pos_name == "Entrance_1") {
        setSceneChangeEventFlow(mEvflName_d, "Remains", 0, 0, 1);
        return;
    }

    if (map_name.findIndex("/WarpIcon") == -1) {
        sead::SafeString entry = "Clear_Remains";
        if (ksys::StageInfo::sIsMainFieldDungeon ||
            pos_name.comparen(entry, entry.calcLength()) == 0) {
            setSceneChangeEventFlow(mEvflName_d, "Field", 0, 0, 1);
        } else {
            entry = "StartPos_Tower";
            if (pos_name.comparen(entry, entry.calcLength()) == 0) {
                sead::FixedSafeString<255> name;
                name.copy(pos_name.getPart(pos_name.findIndex("_") + 1));
                setSceneChangeEventFlow(mEvflName_d, name, 0, 0, 1);
            } else {
                entry = "StartPos_CDungeon";
                if (pos_name.comparen(entry, entry.calcLength()) == 0) {
                    sead::FixedSafeString<8> number;
                    number.copy(pos_name.getPart(entry.calcLength()));
                    bool found = false;
                    for (const char* code : sCDungeonNumbers) {
                        if (number == code) {
                            found = true;
                            break;
                        }
                    }
                    if (found)
                        setSceneChangeEventFlow(mEvflName_d, "CDungeonSP", 0, 0, 1);
                    else
                        setSceneChangeEventFlow(mEvflName_d, "CDungeon_Tower", 0, 0, 1);
                } else {
                    setSceneChangeEventFlow(mEvflName_d, "CDungeon_Tower", 0, 0, 1);
                }
            }
        }
        return;
    }

    auto* mgr = ui::MapAppDataMgr::instance();
    if (ksys::StageInfo::sIsAocField) {
        sead::Vector3f out[2] = {};
        if (SceneMgr::instance() &&
            SceneMgr::instance()->getMapPosition("MasterSword", out, "MainField", nullptr)) {
            mgr->mWarpDestPos = out[0];
            mgr->mWarpDestAngle = out[1].y;
        } else {
            mgr->mWarpDestPos = sead::Vector3f::zero;
            mgr->mWarpDestAngle = 0.0f;
        }

        mgr->mWarpDestMapType = "MainField";

        // The saved map name is unused here; the Master Sword warp always lands in the "F-2"
        // grid cell of MainField.
        const char* map_name_str;
        ksys::gdt::getFlag_PlayerSavePosMapName(&map_name_str);
        sead::FixedSafeString<64> save_pos_map_name;
        save_pos_map_name.copy(map_name_str);

        mgr->mWarpDestMapName = "F-2";
    } else {
        sead::Vector3f pos;
        ksys::gdt::getFlag_PlayerSavePos(&pos);
        mgr->mWarpDestPos = pos;

        const char* map_type_str;
        ksys::gdt::getFlag_PlayerSavePosMapType(&map_type_str);
        sead::FixedSafeString<64> map_type;
        map_type.copy(map_type_str);
        mgr->mWarpDestMapType = map_type;

        const char* map_name_str;
        ksys::gdt::getFlag_PlayerSavePosMapName(&map_name_str);
        sead::FixedSafeString<64> save_pos_map_name;
        save_pos_map_name.copy(map_name_str);
        mgr->mWarpDestMapName = save_pos_map_name;

        mgr->mWarpDestAngle = ksys::gdt::getFlag_PlayerSavePosAngleYDegree();
    }

    setSceneChangeEventFlow(mEvflName_d, "WarpMarker", 0, 0, 1);
}

}  // namespace uking::action
