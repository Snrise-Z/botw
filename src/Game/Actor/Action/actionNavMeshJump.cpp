#include "Game/Actor/Action/actionNavMeshJump.h"

namespace uking::action {

NavMeshJump::NavMeshJump(const InitArg& arg) : JumpTo(arg) {}

void NavMeshJump::playStartAS() {
    playAS("JumpStart", false, 0, 0, -1.0);
}

void NavMeshJump::playJumpingAS() {
    playAS("Jumping", false, 0, 0, -1.0);
}

void NavMeshJump::playEndAS() {
    playAS("JumpEnd", false, 0, 0, -1.0);
}

}  // namespace uking::action
