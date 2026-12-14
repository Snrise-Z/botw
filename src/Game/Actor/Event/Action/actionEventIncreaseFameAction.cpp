#include "Game/Actor/Event/Action/actionEventIncreaseFameAction.h"

#include <prim/seadSafeString.h>
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

EventIncreaseFameAction::EventIncreaseFameAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void EventIncreaseFameAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
}

bool EventIncreaseFameAction::oneShot_() {
    auto* gdt = ksys::gdt::Manager::instance();

    s32 value = 0;
    if (!gdt->getParamBypassPerm().get().getS32(&value, "FamouseValue"))
        return false;

    value += *mValue_d;
    return gdt->setS32(value, "FamouseValue");
}

}  // namespace uking::action
