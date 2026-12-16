#pragma once

#include "Game/Actor/actGiantEnemyIk.h"

namespace uking::act {

/// IK controller of a Stone Talus ("Golem").
class GolemIk : public GiantEnemyIk {
public:
    ~GolemIk() override;
};

}  // namespace uking::act
