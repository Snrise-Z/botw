#include "Game/Actor/Action/actionEquipedOptionalWeaponAction.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Profiles/actOptionalWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

EquipedOptionalWeaponAction::EquipedOptionalWeaponAction(const InitArg& arg) : BindAction(arg) {}

void EquipedOptionalWeaponAction::playBindAS() {}

ksys::act::Actor* EquipedOptionalWeaponAction::getBindParentActor() {
    auto* weapon = sead::DynamicCast<ksys::act::OptionalWeapon>(mActor);
    if (!weapon)
        return nullptr;

    return sead::DynamicCast<ksys::act::Actor>(weapon->mParentLink.getProc(nullptr, nullptr));
}

}  // namespace uking::action
