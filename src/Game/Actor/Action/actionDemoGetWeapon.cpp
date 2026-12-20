#include "Game/Actor/Action/actionDemoGetWeapon.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

DemoGetWeapon::DemoGetWeapon(const InitArg& arg) : DemoGetItem(arg) {}

DemoGetWeapon::~DemoGetWeapon() = default;

bool DemoGetWeapon::init_(sead::Heap* heap) {
    return DemoGetItem::init_(heap);
}

bool DemoGetWeapon::oneShot_() {
    if (!DemoGetItem::oneShot_())
        return false;

    auto* actor = mActor;

    if (auto* weapon = sead::DynamicCast<uking::act::Weapon>(actor)) {
        weapon->setEquipFlagMaybe(true);
        weapon->resetEquipState();
        weapon->sendGetWeaponMsgToParentPlayer();
    }

    actor->getPhysics()->setClothWindFlags(false, false);

    // The original re-fetches the actor before looking up its chemical body.
    actor = mActor;
    if (auto* chemical_body = ksys::act::getChemicalBody(actor))
        chemical_body->setTransform(actor->getMtx(), ksys::phys::PropagateToLinkedMotions{true});

    return true;
}

void DemoGetWeapon::loadParams_() {
    DemoGetItem::loadParams_();
}

}  // namespace uking::action
