#include "Game/Actor/AI/behaviorSwarmPatternDisc.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::behavior {

SwarmPatternDisc::SwarmPatternDisc(const InitArg& arg) : NoisySwarmPattern(arg) {}

SwarmPatternDisc::~SwarmPatternDisc() = default;

bool SwarmPatternDisc::init_(sead::Heap* heap) {
    return NoisySwarmPattern::init_(heap);
}

// NON_MATCHING: The radius load uses a different register and the minimum selects the
// same ring count with the operands of the signed comparison reversed.
void SwarmPatternDisc::enter() {
    NoisySwarmPattern::enter();
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm)
        return;

    // The center unit must exist. For additional units, SInst Radius must give finite,
    // nonzero spacing for the ring count conversion. The default of zero does not.
    auto& units = swarm->mUnits;
    const f32 area = *mRadius * (*mRadius * sead::Mathf::pi());
    const f32 spacing = sead::Mathf::sqrt(area / (units.size() - 1));
    units[0]->mPatternPos = sead::Vector3f::zero;
    s32 index = 1;
    for (s32 ring = 0; index < units.size(); ++ring) {
        const f32 radius = spacing * ring;
        const s32 count =
            sead::Mathi::min(units.size() - index, s32(radius * sead::Mathf::pi2() / spacing));
        for (s32 i = 0; i < count && index < units.size(); ++i, ++index) {
            // Stagger adjacent rings by half an angular step.
            const f32 phase = ring % 2 == 0 ? i + 0.5f : i;
            sead::Vector3f pos(0.0f, radius, 0.0f);
            sead::rotateZ(&pos, phase * sead::Mathf::pi2() / count);
            units[index]->mPatternPos = pos;
        }
    }
}

void SwarmPatternDisc::calc() {
    NoisySwarmPattern::calc();
}

void SwarmPatternDisc::leave() {
    NoisySwarmPattern::leave();
}

void SwarmPatternDisc::loadParams() {
    NoisySwarmPattern::loadParams();
    getF32(&mRadius, "Radius");
}

void SwarmPatternDisc::setSwarmPattern(act::Swarm* swarm, f32 speed) {
    swarm->mMoveController.rotationMode = 5;
    NoisySwarmPattern::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
