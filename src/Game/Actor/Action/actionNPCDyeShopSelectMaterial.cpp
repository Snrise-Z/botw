#include "Game/Actor/Action/actionNPCDyeShopSelectMaterial.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCDyeShopSelectMaterial::NPCDyeShopSelectMaterial(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

NPCDyeShopSelectMaterial::~NPCDyeShopSelectMaterial() = default;

bool NPCDyeShopSelectMaterial::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCDyeShopSelectMaterial::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false, false);

    if (uking::ui::isDyeShopSelectMaterialOpen()) {
        uking::ui::resumeShopScreen();
        return;
    }

    mCounter = 0;
    uking::ui::openDyeShopSelectMaterial();
}

void NPCDyeShopSelectMaterial::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCDyeShopSelectMaterial::loadParams_() {}

void NPCDyeShopSelectMaterial::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);

    if (mCounter >= 2) {
        const s32 item_state = ksys::gdt::getFlag_Shop_ItemState(false);
        const bool decide_trig = ksys::gdt::getFlag_Shop_DecideTrig(false);
        const bool is_open = uking::ui::isDyeShopSelectMaterialOpen();

        if ((decide_trig && item_state == 0) || !is_open) {
            if (decide_trig) {
                ksys::gdt::setFlag_Shop_IsDecide(true, false);
                ksys::gdt::setFlag_Shop_DecideTrig(false, false);
            }

            setFinished();
        }
    } else {
        ++mCounter;
    }
}

}  // namespace uking::action
