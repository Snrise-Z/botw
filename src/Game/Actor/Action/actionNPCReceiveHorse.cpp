#include "Game/Actor/Action/actionNPCReceiveHorse.h"

#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::action {

NPCReceiveHorse::NPCReceiveHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCReceiveHorse::~NPCReceiveHorse() = default;

bool NPCReceiveHorse::oneShot_() {
    uking::act::HorseMgr::instance()->deleteActiveHorse();
    return true;
}

}  // namespace uking::action
