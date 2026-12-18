#include "Game/Actor/Action/actionNPCMakeItem.h"

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/System/UI/UI.h"

namespace uking::action {

NPCMakeItem::NPCMakeItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCMakeItem::~NPCMakeItem() = default;

bool NPCMakeItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: only instruction scheduling differs. The compiler schedules the loads of the
// actor's shop resource and of the porch-include flag in a different order; the control flow and
// side effects are identical.
void NPCMakeItem::enter_(ksys::act::ai::InlineParamPack* params) {
    if (ksys::ui::UI::instance() && ksys::ui::UI::instance()->isMessageDialogOpen())
        ksys::ui::UI::instance()->closeMessageDialog();

    if (auto* npc = sead::DynamicCast<uking::act::NPC>(mActor)) {
        static const char* const sShopTableNames[] = {"Cooking", "Jewelry", "Compound", "Ancient"};
        if (*mIncludePorch_d)
            mHasMakeItemList = npc->getShopData().collectRecipesWithPorchMaterials(
                mActor->getParam()->getRes().mShopData, sShopTableNames[*mShopType_d], false,
                false);
        else
            mHasMakeItemList = npc->getShopData().loadMakeItemNamesFromShopTable(
                mActor->getParam()->getRes().mShopData, sShopTableNames[*mShopType_d]);
    }

    mShopScreenOpen = false;
}

void NPCMakeItem::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCMakeItem::loadParams_() {
    getDynamicParam(&mShopType_d, "ShopType");
    getDynamicParam(&mIncludePorch_d, "IncludePorch");
}

void NPCMakeItem::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);
    setFailed();
}

}  // namespace uking::action
