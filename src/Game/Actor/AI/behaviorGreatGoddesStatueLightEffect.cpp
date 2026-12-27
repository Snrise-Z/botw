#include "Game/Actor/AI/behaviorGreatGoddesStatueLightEffect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::behavior {

GreatGoddesStatueLightEffect::GreatGoddesStatueLightEffect(const InitArg& arg) : Behavior(arg) {}

bool GreatGoddesStatueLightEffect::init_(sead::Heap* heap) {
    return true;
}

void GreatGoddesStatueLightEffect::enter() {}

void GreatGoddesStatueLightEffect::calc() {
    auto* manager = ksys::gdt::Manager::instance();
    if (!manager)
        return;

    bool enabled = false;
    if (manager->getParamBypassPerm().get().getBool(&enabled, mFlagName) && enabled)
        mActor->xlinkEventOn(0x19, true, false);
}

void GreatGoddesStatueLightEffect::leave() {}

void GreatGoddesStatueLightEffect::loadParams() {
    getString(&mFlagName, "FlagName");
}

}  // namespace uking::behavior
