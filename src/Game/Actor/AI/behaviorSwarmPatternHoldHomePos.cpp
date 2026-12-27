#include "Game/Actor/AI/behaviorSwarmPatternHoldHomePos.h"

#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

SwarmPatternHoldHomePos::SwarmPatternHoldHomePos(const InitArg& arg) : SwarmPatternBase(arg) {}

SwarmPatternHoldHomePos::~SwarmPatternHoldHomePos() = default;

bool SwarmPatternHoldHomePos::init_(sead::Heap* heap) {
    return SwarmPatternBase::init_(heap);
}

void SwarmPatternHoldHomePos::enter() {
    SwarmPatternBase::enter();
}

void SwarmPatternHoldHomePos::calc() {
    SwarmPatternBase::calc();
}

void SwarmPatternHoldHomePos::leave() {
    SwarmPatternBase::leave();
}

void SwarmPatternHoldHomePos::loadParams() {
    SwarmPatternBase::loadParams();
    getS32(&mRotateType, "RotateType");
}

void SwarmPatternHoldHomePos::setSwarmPattern(act::Swarm* swarm, f32 speed) {
    SwarmPatternBase::setSwarmPattern(swarm, speed);
    swarm->mMoveController.moveMode = 1;
    const s32 type = *mRotateType;
    swarm->mMoveController.rotationMode = type >= 1 && type <= 8 ? type : 1;
}

}  // namespace uking::behavior
