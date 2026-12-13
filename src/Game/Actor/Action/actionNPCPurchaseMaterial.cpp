#include "Game/Actor/Action/actionNPCPurchaseMaterial.h"

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

NPCPurchaseMaterial::NPCPurchaseMaterial(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCPurchaseMaterial::~NPCPurchaseMaterial() = default;

bool NPCPurchaseMaterial::oneShot_() {
    auto* gdm = ksys::gdt::Manager::instance();

    const s32 mamo = uking::ui::PauseMenuDataMgr::instance()->calculateEnemyMaterialMamo();
    if (!gdm->setS32(mamo, "AllMaterialValue"))
        return false;

    gdm->incrementS32(mamo, "CurrentMamo");
    uking::ui::PauseMenuDataMgr::instance()->removeAllEnemyMaterials();
    return true;
}

}  // namespace uking::action
