#include "Game/Actor/AI/behaviorNoisySwarmPattern.h"

#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

NoisySwarmPattern::NoisySwarmPattern(const InitArg& arg) : SwarmPatternBase(arg) {}

NoisySwarmPattern::~NoisySwarmPattern() = default;

bool NoisySwarmPattern::init_(sead::Heap* heap) {
    return SwarmPatternBase::init_(heap);
}

void NoisySwarmPattern::enter() {
    SwarmPatternBase::enter();
}

void NoisySwarmPattern::calc() {
    SwarmPatternBase::calc();
}

void NoisySwarmPattern::leave() {
    SwarmPatternBase::leave();
}

void NoisySwarmPattern::loadParams() {
    SwarmPatternBase::loadParams();
    getF32(&mNoiseMax, "NoiseMax");
}

void NoisySwarmPattern::setSwarmPattern(act::Swarm* swarm, f32 speed) {
    swarm->mMoveController.moveMode = 3;
    swarm->mMoveController.speed = speed;
    swarm->mMoveController.noise = *mNoiseMax;
}

}  // namespace uking::behavior
