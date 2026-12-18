#include "Game/Actor/Action/actionNPCSalePictureReception.h"

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCSalePictureReception::NPCSalePictureReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCSalePictureReception::~NPCSalePictureReception() = default;

bool NPCSalePictureReception::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCSalePictureReception::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false, false);

    if (uking::ui::isShopSaleOpen()) {
        uking::ui::resumeShopScreen();
        return;
    }

    mHasShopData = false;

    auto* npc = sead::DynamicCast<uking::act::NPC>(mActor);
    if (!npc)
        return;

    if (npc->getShopData().giveItem(mActor->getParam()->getRes().mShopData, mActor->getName(),
                                    mTableName_d, false))
        mHasShopData = true;

    mCounter = 0;
    uking::ui::openShopSalePicture(&npc->getShopData());
}

void NPCSalePictureReception::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCSalePictureReception::loadParams_() {
    getDynamicParam(&mTableName_d, "TableName");
}

void NPCSalePictureReception::calc_() {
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

        if (!uking::ui::isShopSaleOpen()) {
            if (auto* npc = sead::DynamicCast<uking::act::NPC>(getActor()))
                npc->getShopData().saveStockToGameData(getActor()->getName());
            setFinished();
        }
    } else {
        ++mCounter;
    }
}

}  // namespace uking::action
