#include "Game/Actor/AI/behaviorSwarmPatternCross.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"

namespace uking::behavior {

SwarmPatternCross::SwarmPatternCross(const InitArg& arg) : NoisySwarmPattern(arg) {}

SwarmPatternCross::~SwarmPatternCross() = default;

bool SwarmPatternCross::init_(sead::Heap* heap) {
    return NoisySwarmPattern::init_(heap);
}

// NON_MATCHING: The two coordinates on the second arm use exchanged temporary registers.
void SwarmPatternCross::enter() {
    NoisySwarmPattern::enter();
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm)
        return;

    // As in DoubleRing, the two arms require at least two units for a nonzero divisor.
    const s32 num_units = swarm->mUnits.size();
    const s32 half = num_units / 2;
    const f32 step = *mWidth / half;
    const f32 half_width = *mWidth * 0.5f;
    for (s32 i = 0; i < num_units; ++i) {
        sead::Vector3f pos;
        if (i < half) {
            const f32 x = step * i - half_width;
            pos.set(x, x, sead::GlobalRandom::instance()->getF32() * 0.1f);
        } else {
            const f32 offset = step * (i - half);
            pos.set(offset - half_width, half_width - offset, 0.0f);
        }
        swarm->mUnits[i]->mPatternPos = pos;
    }
}

void SwarmPatternCross::calc() {
    NoisySwarmPattern::calc();
}

void SwarmPatternCross::leave() {
    NoisySwarmPattern::leave();
}

void SwarmPatternCross::loadParams() {
    NoisySwarmPattern::loadParams();
    getF32(&mWidth, "Width");
}

void SwarmPatternCross::setSwarmPattern(act::Swarm* swarm, f32 speed) {
    swarm->mMoveController.rotationMode = 5;
    NoisySwarmPattern::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
