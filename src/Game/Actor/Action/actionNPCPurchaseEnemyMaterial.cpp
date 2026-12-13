#include "Game/Actor/Action/actionNPCPurchaseEnemyMaterial.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCPurchaseEnemyMaterial::NPCPurchaseEnemyMaterial(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

NPCPurchaseEnemyMaterial::~NPCPurchaseEnemyMaterial() = default;

bool NPCPurchaseEnemyMaterial::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCPurchaseEnemyMaterial::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false, false);

    if (uking::ui::isShopPurchaseEnemyMaterialOpen()) {
        uking::ui::resumeShopScreen();
        return;
    }

    mCounter = 0;
    uking::ui::openShopPurchaseEnemyMaterial();
}

void NPCPurchaseEnemyMaterial::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);

    if (mCounter >= 2) {
        if (ksys::gdt::getFlag_Shop_DecideTrig(false)) {
            ksys::gdt::setFlag_Shop_IsDecide(true, false);
            ksys::gdt::setFlag_Shop_CurrentItemState(ksys::gdt::getFlag_Shop_ItemState(false),
                                                     false);

            const char* item_name;
            ksys::gdt::getFlag_Shop_SelectItemName(&item_name, false);
            ksys::gdt::setFlag_Shop_SelectItemNameJpn(item_name, false);

            ksys::gdt::setFlag_Shop_DecideTrig(false, false);
            setFinished();
        } else if (!uking::ui::isShopPurchaseEnemyMaterialOpen()) {
            setFinished();
        }
    } else {
        ++mCounter;
    }
}

}  // namespace uking::action
