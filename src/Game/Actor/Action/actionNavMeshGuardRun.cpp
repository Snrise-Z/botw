#include "Game/Actor/Action/actionNavMeshGuardRun.h"

namespace uking::action {

NavMeshGuardRun::NavMeshGuardRun(const InitArg& arg) : NavMeshMoveBase(arg) {}

NavMeshGuardRun::~NavMeshGuardRun() = default;

void NavMeshGuardRun::playMoveAS() {
    playAS("GuardRun", true, 0, 0, -1.0);
}

}  // namespace uking::action
