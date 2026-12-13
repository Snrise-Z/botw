#include "Game/Actor/Action/actionNPCRegisterHorse.h"

#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

NPCRegisterHorse::NPCRegisterHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCRegisterHorse::~NPCRegisterHorse() = default;

// NON_MATCHING: the returned boolean is normalised with an extra masking step instead of being
// materialised with a conditional branch; the logic is identical.
bool NPCRegisterHorse::oneShot_() {
    auto& link = uking::act::HorseMgr::instance()->getRiddenHorseLink();
    if (!link.hasProc())
        return false;
    if (uking::act::HorseMgr::instance()->isActiveHorseLink(link))
        return false;

    auto* gdm = ksys::gdt::Manager::instance();
    if (!gdm)
        return false;

    const char* name;
    if (!gdm->getParamBypassPerm().get().getStr64(&name, "Horse_NewName"))
        return false;

    if (!uking::act::HorseMgr::instance()->registerNpcHorse(&link, name, false))
        return false;
    return true;
}

}  // namespace uking::action
