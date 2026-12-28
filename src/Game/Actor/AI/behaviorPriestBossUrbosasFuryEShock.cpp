#include "Game/Actor/AI/behaviorPriestBossUrbosasFuryEShock.h"

namespace uking::behavior {

PriestBossUrbosasFuryEShock::PriestBossUrbosasFuryEShock(const InitArg& arg) : Behavior(arg) {}

PriestBossUrbosasFuryEShock::~PriestBossUrbosasFuryEShock() = default;

bool PriestBossUrbosasFuryEShock::init_(sead::Heap* heap) {
    return true;
}

void PriestBossUrbosasFuryEShock::enter() {
    *mPriestBossUrbosasFuryEShock_a = *mElectricShock_s;
}

void PriestBossUrbosasFuryEShock::calc() {}

// The normal and giant reaction AIs clear the shared flag on entry.
void PriestBossUrbosasFuryEShock::leave() {}

void PriestBossUrbosasFuryEShock::loadParams() {
    getBool(&mElectricShock_s, "ElectricShock");
    getAITreeVariable(&mPriestBossUrbosasFuryEShock_a, "PriestBossUrbosasFuryEShock");
}

}  // namespace uking::behavior
