#pragma once

#include "Game/Actor/actSwarmPlacement.h"

namespace uking::act {

class SwarmRingStackPlacement : public SwarmPlacement {
public:
    SwarmRingStackPlacement();
    ~SwarmRingStackPlacement() override;
    s32 getAttackBodyCount(s32 num_units) const override;
    s32 getTargetBodyCount(s32 num_units) const override;
    void attachAttackBodies(Bodies& bodies, const Units& units) override;
    void attachTargetBodies(Bodies& bodies, const Units& units) override;
    void placeUnits(Swarm* swarm, SetUnitPos set_pos) override;
};
KSYS_CHECK_SIZE_NX150(SwarmRingStackPlacement, 0x8);

}  // namespace uking::act
