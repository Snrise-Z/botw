#pragma once

#include <container/seadBuffer.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

class Swarm;
class SwarmBodyLink;
class SwarmUnitBase;

/// A formation distributes the units and chooses which ones the attack and target bodies follow.
class SwarmPlacement {
public:
    using Bodies = sead::Buffer<SwarmBodyLink>;
    using Units = sead::Buffer<SwarmUnitBase*>;
    using SetUnitPos = void (*)(SwarmUnitBase* unit, const sead::Vector3f& pos);

    virtual ~SwarmPlacement() = default;
    virtual void resetMovement(Swarm* swarm);
    virtual s32 getAttackBodyCount(s32 num_units) const = 0;
    virtual s32 getTargetBodyCount(s32 num_units) const = 0;
    virtual void attachAttackBodies(Bodies& bodies, const Units& units) = 0;
    virtual void attachTargetBodies(Bodies& bodies, const Units& units) = 0;
    virtual void placeUnits(Swarm* swarm, SetUnitPos set_pos) = 0;
};
KSYS_CHECK_SIZE_NX150(SwarmPlacement, 0x8);

}  // namespace uking::act
