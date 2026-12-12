#include "Game/Actor/Action/actionNavMeshGuardWalk.h"

namespace uking::action {

NavMeshGuardWalk::NavMeshGuardWalk(const InitArg& arg) : NavMeshMoveBase(arg) {}

NavMeshGuardWalk::~NavMeshGuardWalk() = default;

void NavMeshGuardWalk::playMoveAS() {
    playAS("GuardWalk", true, 0, 0, -1.0);
}

}  // namespace uking::action
