#include "Game/Actor/Action/actionNavMeshGrabLeftWalk.h"

namespace uking::action {

NavMeshGrabLeftWalk::NavMeshGrabLeftWalk(const InitArg& arg) : NavMeshMoveBase(arg) {}

void NavMeshGrabLeftWalk::playMoveAS() {
    playAS("GrabLeftWalk", false, 0, 0, -1.0);
}

}  // namespace uking::action
