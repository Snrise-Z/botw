#include "Game/Actor/Action/actionNPCDyeShopReception.h"

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCDyeShopReception::NPCDyeShopReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCDyeShopReception::~NPCDyeShopReception() = default;

bool NPCDyeShopReception::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCDyeShopReception::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false, false);
    ksys::gdt::setFlag_ColorChange_MaterialIndex(-1, false);

    if (uking::ui::isDyeShopOpen())
        return;

    auto* npc = sead::DynamicCast<uking::act::NPC>(mActor);
    if (!npc)
        return;

    auto& shop_data = npc->getShopData();
    mHasShopData = false;
    if (shop_data.giveItem(mActor->getParam()->getRes().mShopData, mActor->getName(), "Normal",
                           false))
        mHasShopData = true;

    mCounter = 0;
    uking::ui::openDyeShop(&shop_data);
}

void NPCDyeShopReception::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);

    if (!mHasShopData) {
        setFailed();
        return;
    }

    if (mCounter >= 2) {
        if (ksys::gdt::getFlag_Shop_DecideTrig(false)) {
            ksys::gdt::setFlag_Shop_IsDecide(true, false);
            ksys::gdt::setFlag_Shop_DecideTrig(false, false);
        }

        if (!uking::ui::isDyeShopOpen())
            setFinished();
    } else {
        ++mCounter;
    }
}

}  // namespace uking::action
