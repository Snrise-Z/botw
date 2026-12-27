#include "Game/Actor/AI/behaviorSwarmPatternBeeAttack.h"

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"

namespace uking::behavior {

SwarmPatternBeeAttack::SwarmPatternBeeAttack(const InitArg& arg) : NoisySwarmPattern(arg) {}

SwarmPatternBeeAttack::~SwarmPatternBeeAttack() = default;

bool SwarmPatternBeeAttack::init_(sead::Heap* heap) {
    return NoisySwarmPattern::init_(heap);
}

void SwarmPatternBeeAttack::enter() {
    NoisySwarmPattern::enter();
}

// NON_MATCHING: The compiler shares the horizontal and depth products, negating the
// product rather than the nonzero index. At the tip the depth remains negative zero.
void SwarmPatternBeeAttack::calc() {
    NoisySwarmPattern::calc();
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm)
        return;

    // Like DoubleRing, this needs at least two allocated units. Releasing a unit changes
    // the active count, not the size of the buffer used to split the two groups.
    const s32 num_units = swarm->mUnits.size();
    const s32 group_size = num_units / 2;
    // Both groups share a tip. Behind it, successive bees alternate sides of the wedge.
    for (s32 i = 0; i < num_units; ++i) {
        auto* unit = swarm->mUnits[i];
        if (!unit)
            continue;

        const s32 index = i % group_size;
        const f32 offset = index * 0.1f;
        sead::Vector3f pos(0.0f, 0.0f, -offset);
        if (index != 0) {
            pos.x += index % 2 == 0 ? offset : -offset;
            pos.z += (i / group_size) * -0.5f;
        }
        unit->mPatternPos = pos;
    }
}

void SwarmPatternBeeAttack::leave() {
    NoisySwarmPattern::leave();
}

void SwarmPatternBeeAttack::loadParams() {
    NoisySwarmPattern::loadParams();
    getF32(&mDepth, "Depth");
    getF32(&mWidth, "Width");
}

void SwarmPatternBeeAttack::setSwarmPattern(act::Swarm* swarm, f32 speed) {
    swarm->mMoveController.rotationMode = 7;
    NoisySwarmPattern::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
