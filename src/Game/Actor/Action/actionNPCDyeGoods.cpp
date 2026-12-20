#include "Game/Actor/Action/actionNPCDyeGoods.h"

#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/UI/uiPauseMenuDataMgr.h"

namespace uking::action {

NPCDyeGoods::NPCDyeGoods(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCDyeGoods::~NPCDyeGoods() = default;

bool NPCDyeGoods::oneShot_() {
    if (auto* data_mgr = uking::ui::PauseMenuDataMgr::instance())
        data_mgr->dyeEquippedArmor();

    if (auto* carry_box_mgr = uking::PlayerCarryBoxMgr::instance())
        carry_box_mgr->handleCarryBoxEventMaybe(0, nullptr);

    return true;
}

}  // namespace uking::action
