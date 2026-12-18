#include "Game/Actor/Action/actionNPCSaleCollectedItem.h"

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCSaleCollectedItem::NPCSaleCollectedItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCSaleCollectedItem::~NPCSaleCollectedItem() = default;

bool NPCSaleCollectedItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCSaleCollectedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false, false);

    if (uking::ui::isShopSaleCollectedItemOpen()) {
        uking::ui::resumeShopScreen();
        return;
    }

    mCounter = 0;
    mHasShopData = false;

    auto* npc = sead::DynamicCast<uking::act::NPC>(mActor);
    if (!npc)
        return;

    if (npc->getShopData().giveItem(mActor->getParam()->getRes().mShopData, mActor->getName(),
                                    mTableName_d, true))
        mHasShopData = true;

    uking::ui::openShopSaleCollectedItem(&npc->getShopData());
}

void NPCSaleCollectedItem::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCSaleCollectedItem::loadParams_() {
    getDynamicParam(&mTableName_d, "TableName");
}

void NPCSaleCollectedItem::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);

    if (!mHasShopData) {
        setFailed();
        return;
    }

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
        }

        if (!uking::ui::isShopSaleCollectedItemOpen()) {
            if (auto* npc = sead::DynamicCast<uking::act::NPC>(getActor()))
                npc->getShopData().saveStockToGameData(getActor()->getName());
            setFinished();
        }
    } else {
        ++mCounter;
    }
}

}  // namespace uking::action
