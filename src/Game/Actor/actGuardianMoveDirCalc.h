#pragma once

#include "Game/Actor/actGuardian.h"

namespace uking::act {

/// Base class of the Guardian actions that lets them provide a movement direction.
class GuardianMoveDirCalc {
public:
    virtual void calcMoveDir(Guardian::MoveCtl* move, Guardian* guardian);
};

}  // namespace uking::act
