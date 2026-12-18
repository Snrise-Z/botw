#include "Game/Actor/Action/actionNPCMakeArtifact.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCMakeArtifact::NPCMakeArtifact(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCMakeArtifact::~NPCMakeArtifact() {
    mShopData.freeItemBuffer();
}

bool NPCMakeArtifact::init_(sead::Heap* heap) {
    mShopData.initFromBshopMaybe(mActor->getParam()->getRes().mShopData, heap);
    return true;
}

void NPCMakeArtifact::enter_(ksys::act::ai::InlineParamPack* params) {
    mHasMakeItemList =
        mShopData.loadMakeItemNamesFromShopTable(mActor->getParam()->getRes().mShopData, "Ancient");
    mShopScreenOpen = false;
    ksys::gdt::setFlag_Shop_IsDecide(false, false);
}

void NPCMakeArtifact::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCMakeArtifact::loadParams_() {}

void NPCMakeArtifact::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);

    if (!mHasMakeItemList) {
        setFailed();
        return;
    }

    if (mShopScreenOpen) {
        if (!uking::ui::isShopMakeArtifactOpen()) {
            setFinished();
            return;
        }

        if (!ksys::gdt::getFlag_Shop_DecideTrig(false))
            return;

        ksys::gdt::setFlag_Shop_IsDecide(true, false);
        ksys::gdt::setFlag_Shop_CurrentItemState(ksys::gdt::getFlag_Shop_ItemState(false), false);

        const char* item_name;
        ksys::gdt::getFlag_Shop_SelectItemName(&item_name, false);
        ksys::gdt::setFlag_PlacedItemName(item_name, false);
        ksys::gdt::setFlag_Shop_SelectItemNameJpn(item_name, false);

        ksys::gdt::setFlag_Shop_DecideTrig(false, false);
        setFinished();
        return;
    }

    if (uking::ui::isShopMakeArtifactOpen())
        uking::ui::resumeShopScreen();
    else
        uking::ui::openShopMakeArtifact(&mShopData);
    mShopScreenOpen = true;
}

}  // namespace uking::action
