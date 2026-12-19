#include "Game/Actor/Action/actionEquipDisplayGet.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEquipDisplayChild.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

EquipDisplayGet::EquipDisplayGet(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EquipDisplayGet::~EquipDisplayGet() = default;

bool EquipDisplayGet::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EquipDisplayGet::enter_(ksys::act::ai::InlineParamPack* params) {
    pickUpDisplayedEquip();
    setFinished();
}

void EquipDisplayGet::leave_() {
    ksys::act::ai::Action::leave_();
}

void EquipDisplayGet::loadParams_() {
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

void EquipDisplayGet::calc_() {
    ksys::act::ai::Action::calc_();
}

void EquipDisplayGet::pickUpDisplayedEquip() {
    if (uking::act::isEquipStandSlotOccupied(*mEquipStandSlot_m)) {
        uking::act::clearEquipStandSlotFlags(*mEquipStandSlot_m);

        auto* base = *static_cast<uking::AITreeVariableBase**>(mEquipDisplayChild_a);
        auto* child = sead::DynamicCast<uking::act::EquipDisplayChild>(base);
        if (!child)
            return;

        auto* proc = child->mLink.getProc(nullptr, nullptr);
        if (auto* proc_actor = sead::DynamicCast<ksys::act::Actor>(proc)) {
            ksys::act::callGetDemoHandler2(getActor(), proc_actor, proc_actor->getName());
            uking::ui::openPickUpScreen(proc_actor);
            proc_actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        }

        child->mLink.reset();
    } else {
        auto* base = *static_cast<uking::AITreeVariableBase**>(mEquipDisplayChild_a);
        auto* child = sead::DynamicCast<uking::act::EquipDisplayChild>(base);
        if (!child)
            return;

        child->mLink.reset();
    }
}

}  // namespace uking::action
