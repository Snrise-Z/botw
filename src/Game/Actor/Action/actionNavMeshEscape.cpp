#include "Game/Actor/Action/actionNavMeshEscape.h"

namespace uking::action {

NavMeshEscape::NavMeshEscape(const InitArg& arg) : NavMeshMoveBase(arg) {}

void NavMeshEscape::playMoveAS() {
    playAS("Escape", true, 0, 0, -1.0);
}

}  // namespace uking::action
