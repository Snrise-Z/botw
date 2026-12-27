#pragma once

#include "Game/Actor/actSwarmUnitBase.h"

namespace uking::act {

/// A unit driven entirely by the swarm's movement controller.
class SwarmPlainUnit : public SwarmUnitBase {
    SEAD_RTTI_OVERRIDE(SwarmPlainUnit, SwarmUnitBase)
public:
    SwarmPlainUnit();
    ~SwarmPlainUnit() override;
};
KSYS_CHECK_SIZE_NX150(SwarmPlainUnit, 0xd8);

}  // namespace uking::act
