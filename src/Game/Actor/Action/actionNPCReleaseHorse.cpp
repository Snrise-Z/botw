#include "Game/Actor/Action/actionNPCReleaseHorse.h"

#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

NPCReleaseHorse::NPCReleaseHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCReleaseHorse::~NPCReleaseHorse() = default;

bool NPCReleaseHorse::oneShot_() {
    s32 slot;
    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm->getParamBypassPerm().get().getS32(&slot, "Horse_SelectedIndex"))
        return false;

    uking::act::HorseMgr::instance()->unregisterHorseSlot(slot, true, false, -1);
    return true;
}

}  // namespace uking::action
