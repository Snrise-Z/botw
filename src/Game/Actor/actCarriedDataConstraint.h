#pragma once

#include "Game/Actor/actCarriedData.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// The physics constraint that attaches a carried actor to its carrier.
///
/// Only the parts that decompiled code needs so far are modelled here.
class CarriedDataConstraint : public CarriedData {
public:
    explicit CarriedDataConstraint(ksys::act::Actor* actor);

    void updateGravityAndInheritVelocity(ksys::act::Actor* carrier) override;
    void reset() override;

    // 0x30: the constraint object, its mass and inertia settings and its separation timer;
    // none of them are modelled yet.
    u8 _30[0x28];
};
KSYS_CHECK_SIZE_NX150(CarriedDataConstraint, 0x58);

}  // namespace uking::act
