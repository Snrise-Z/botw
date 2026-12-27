#include "Game/Actor/actGiantArmIk.h"

namespace uking::act {

GiantArmIk::~GiantArmIk() = default;

// NON_MATCHING: the vector copies use a combined X/Y load and reload both constant vectors
// for the second arm instead of keeping their components in registers.
void GiantArmIk::reset() {
    for (auto& arm : mArms) {
        arm.positionWeight = 0.0f;
        arm.rotationWeight = 0.0f;
        arm.groundNormal.set(sead::Vector3f::ey);
        arm.flags.makeAllZero();
        arm.adjustedTarget.set(sead::Vector3f::zero);
    }
}

}  // namespace uking::act
