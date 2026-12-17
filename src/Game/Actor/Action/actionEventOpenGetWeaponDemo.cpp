#include "Game/Actor/Action/actionEventOpenGetWeaponDemo.h"

#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"

namespace uking::action {

EventOpenGetWeaponDemo::EventOpenGetWeaponDemo(const InitArg& arg) : EventOpenGetDemo(arg) {}

EventOpenGetWeaponDemo::~EventOpenGetWeaponDemo() = default;

void EventOpenGetWeaponDemo::calc_() {
    EventOpenGetDemo::calc_();

    if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(mActor)) {
        if (weapon->isStateUnequipping())
            weapon->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

}  // namespace uking::action
