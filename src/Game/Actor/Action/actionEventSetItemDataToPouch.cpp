#include "Game/Actor/Action/actionEventSetItemDataToPouch.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::action {

EventSetItemDataToPouch::EventSetItemDataToPouch(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSetItemDataToPouch::~EventSetItemDataToPouch() = default;

bool EventSetItemDataToPouch::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventSetItemDataToPouch::oneShot_() {
    if (mTargetActorName_d.isEmpty())
        return false;

    uking::act::WeaponModifierInfo modifier;
    modifier.set(*mSharpWeaponAddType_d, *mSharpWeaponAddValue_d);
    uking::act::setItemDataToPouch(mTargetActorName_d, &modifier);
    return true;
}

void EventSetItemDataToPouch::loadParams_() {
    getDynamicParam(&mSharpWeaponAddValue_d, "SharpWeaponAddValue");
    getDynamicParam(&mSharpWeaponAddType_d, "SharpWeaponAddType");
    getDynamicParam(&mTargetActorName_d, "TargetActorName");
}

}  // namespace uking::action
