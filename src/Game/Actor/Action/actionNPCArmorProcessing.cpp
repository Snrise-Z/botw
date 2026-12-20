#include "Game/Actor/Action/actionNPCArmorProcessing.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCArmorProcessing::NPCArmorProcessing(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCArmorProcessing::~NPCArmorProcessing() = default;

bool NPCArmorProcessing::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCArmorProcessing::enter_(ksys::act::ai::InlineParamPack* params) {
    mOpenedShopArmorProcessing = false;
    ksys::gdt::setFlag_Shop_IsDecide(false, false);
}

void NPCArmorProcessing::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCArmorProcessing::loadParams_() {
    getDynamicParam(&mArmorProcessingRank_d, "ArmorProcessingRank");
}

void NPCArmorProcessing::calc_() {
    uking::act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(mActor, 0.0f);

    if (!mOpenedShopArmorProcessing) {
        const s32 rank = mArmorProcessingRank_d ? *mArmorProcessingRank_d : 2;
        if (uking::ui::isShopArmorProcessing())
            uking::ui::resumeShopScreen();
        else
            uking::ui::openShopArmorProcessing(rank);
        mOpenedShopArmorProcessing = true;
        return;
    }

    if (uking::ui::isShopArmorProcessing()) {
        if (!ksys::gdt::getFlag_Shop_DecideTrig(false))
            return;

        ksys::gdt::setFlag_Shop_IsDecide(true, false);
        ksys::gdt::setFlag_Shop_CurrentItemState(ksys::gdt::getFlag_Shop_ItemState(false), false);

        const char* item_name;
        ksys::gdt::getFlag_Shop_SelectItemName(&item_name, false);
        ksys::gdt::setFlag_PlacedItemName(item_name, false);
        ksys::gdt::setFlag_Shop_SelectItemNameJpn(item_name, false);
        ksys::gdt::setFlag_Shop_DecideTrig(false, false);
    }

    setFinished();
}

}  // namespace uking::action
