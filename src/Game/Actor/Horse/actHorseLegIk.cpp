#include "Game/Actor/Horse/actHorseLegIk.h"

#include "KingSystem/Physics/Rig/physTwoBoneIk.h"

namespace uking::act {

void HorseLegIk::destroy() {
    for (auto* solver : mSolvers) {
        if (solver)
            solver->destroy();
    }
    delete this;
}

HorseLegIk::~HorseLegIk() = default;

}  // namespace uking::act
