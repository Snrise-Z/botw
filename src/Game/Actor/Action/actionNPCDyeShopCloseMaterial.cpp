#include "Game/Actor/Action/actionNPCDyeShopCloseMaterial.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCDyeShopCloseMaterial::NPCDyeShopCloseMaterial(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCDyeShopCloseMaterial::~NPCDyeShopCloseMaterial() = default;

bool NPCDyeShopCloseMaterial::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool NPCDyeShopCloseMaterial::oneShot_() {
    if (uking::ui::isDyeShopSelectMaterialOpen())
        uking::ui::closeDyeShopSelectMaterial();

    return true;
}

void NPCDyeShopCloseMaterial::loadParams_() {}

}  // namespace uking::action
