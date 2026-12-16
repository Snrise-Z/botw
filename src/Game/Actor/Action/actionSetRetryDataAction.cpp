#include "Game/Actor/Action/actionSetRetryDataAction.h"

#include "Game/Save/SaveSystem.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/GameData/gdtSpecialFlagNames.h"

namespace uking::action {

SetRetryDataAction::SetRetryDataAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetRetryDataAction::~SetRetryDataAction() = default;

bool SetRetryDataAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetRetryDataAction::oneShot_() {
    auto* pause_menu = ui::PauseMenuDataMgr::instance();
    auto* gdt_manager = ksys::gdt::Manager::instance();
    if (pause_menu && gdt_manager) {
        if (pause_menu->cannotGetItem(sead::SafeString("Weapon_Bow_071"), 1)) {
            s32 max = 0;
            const sead::SafeString flag_name = ksys::gdt::flagname::BowPorchStockNum();
            if (gdt_manager->getParam().get1().getBuffer1()->getMaxValueForS32(&max, flag_name)) {
                const s32 num = ksys::gdt::getFlag_BowPorchStockNum();
                if (num < max) {
                    ksys::gdt::setFlag_BowPorchStockNum(num + 1);
                    ksys::gdt::setFlag_IsTempAddBowPouch(true);
                }
            }
        }
    }

    auto* save_system = SaveSystem::instance();
    if (save_system && !save_system->setRetryData())
        return false;
    return true;
}

void SetRetryDataAction::loadParams_() {}

}  // namespace uking::action
