#include "Game/Actor/AI/behaviorSwarmPatternBase.h"

#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

SwarmPatternBase::SwarmPatternBase(const InitArg& arg) : Behavior(arg) {}

SwarmPatternBase::~SwarmPatternBase() = default;

bool SwarmPatternBase::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void SwarmPatternBase::enter() {
    if (!*mIsAutoMove)
        return;

    if (auto* swarm = sead::DynamicCast<act::Swarm>(mActor)) {
        setSwarmPattern(swarm, *mSpeed);
        act::setSwarmUnitsRandomAccRate(swarm, *mAccRateMin, *mAccRateMax);
    }
}

// Static formations are followed by the swarm's own movement controller.
void SwarmPatternBase::calc() {}

void SwarmPatternBase::leave() {
    if (!*mIsAutoMove)
        return;

    if (auto* swarm = sead::DynamicCast<act::Swarm>(mActor)) {
        swarm->mMoveController.moveMode = 0;
        swarm->mMoveController.rotationMode = 0;
    }
}

void SwarmPatternBase::loadParams() {
    getF32(&mSpeed, "Speed");
    getF32(&mAccRateMin, "AccRateMin");
    getF32(&mAccRateMax, "AccRateMax");
    getBool(&mIsAutoMove, "IsAutoMove");
}

void SwarmPatternBase::setSwarmPattern(act::Swarm* swarm, f32 speed) {
    swarm->mMoveController.moveMode = 2;
    swarm->mMoveController.rotationMode = 3;
    swarm->mMoveController.speed = speed;
}

}  // namespace uking::behavior
