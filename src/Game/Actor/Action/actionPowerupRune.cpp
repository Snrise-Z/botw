#include "Game/Actor/Action/actionPowerupRune.h"

namespace uking::action {

PowerupRune::PowerupRune(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PowerupRune::~PowerupRune() = default;

bool PowerupRune::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool PowerupRune::oneShot_() {
    if (*mRuneType_d == 2)
        powerupRuneStuff(true);

    return true;
}

void PowerupRune::loadParams_() {
    getDynamicParam(&mRuneType_d, "RuneType");
}

}  // namespace uking::action
