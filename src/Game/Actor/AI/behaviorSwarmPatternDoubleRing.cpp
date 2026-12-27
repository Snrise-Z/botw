#include "Game/Actor/AI/behaviorSwarmPatternDoubleRing.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::behavior {

SwarmPatternDoubleRing::SwarmPatternDoubleRing(const InitArg& arg) : NoisySwarmPattern(arg) {}

SwarmPatternDoubleRing::~SwarmPatternDoubleRing() = default;

bool SwarmPatternDoubleRing::init_(sead::Heap* heap) {
    return NoisySwarmPattern::init_(heap);
}

// NON_MATCHING: The final X addition exchanges the ring center and the rotated offset.
void SwarmPatternDoubleRing::enter() {
    NoisySwarmPattern::enter();
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm)
        return;

    // Swarm::prepareInit_ uses a positive SubUnitNum or falls back to SwarmSubActorNum.
    // It enforces [4, SwarmSubActorNum] unless spawns are blocked. Even in that case
    // this split requires at least two units so the divisor is nonzero.
    const s32 num_units = swarm->mUnits.size();
    const s32 half = num_units / 2;
    const f32 radius = *mRadius;
    const f32 step = sead::Mathf::pi2() / half;
    const f32 offset = *mCenterOffsetHalf;
    for (s32 i = 0; i < num_units; ++i) {
        sead::Vector3f pos(0.0f, radius, 0.0f);
        sead::rotateZ(&pos, step * (i % half));
        const f32 center = i / half == 0 ? offset : -offset;
        pos.x += center;
        swarm->mUnits[i]->mPatternPos = pos;
    }
}

void SwarmPatternDoubleRing::calc() {
    NoisySwarmPattern::calc();
}

void SwarmPatternDoubleRing::leave() {
    NoisySwarmPattern::leave();
}

void SwarmPatternDoubleRing::loadParams() {
    NoisySwarmPattern::loadParams();
    getF32(&mRadius, "Radius");
    getF32(&mCenterOffsetHalf, "CenterOffsetHalf");
}

void SwarmPatternDoubleRing::setSwarmPattern(act::Swarm* swarm, f32 speed) {
    swarm->mMoveController.rotationMode = 5;
    NoisySwarmPattern::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
