#include "Game/Actor/Action/actionNavMeshWalk.h"

namespace uking::action {

NavMeshWalk::NavMeshWalk(const InitArg& arg) : NavMeshMoveBase(arg) {}

void NavMeshWalk::playMoveAS() {
    playAS("Walk", true, 0, 0, -1.0);
}

}  // namespace uking::action
