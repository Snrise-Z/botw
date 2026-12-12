#include "Game/Actor/Action/actionNavMeshRun.h"

namespace uking::action {

NavMeshRun::NavMeshRun(const InitArg& arg) : NavMeshMoveBase(arg) {}

void NavMeshRun::playMoveAS() {
    playAS("Run", true, 0, 0, -1.0);
}

}  // namespace uking::action
