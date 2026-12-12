#pragma once

#include "Game/Actor/Player/actPlayerBase.h"

namespace uking::act {

/// Concrete player actor. Only the members needed by already decompiled code are declared.
class Player : public PlayerBase {
public:
    void initResidentActors();
};

}  // namespace uking::act
