#include "Game/Actor/AI/behaviorSwarmPatternMovingSphere.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::behavior {

SwarmPatternMovingSphere::SwarmPatternMovingSphere(const InitArg& arg) : SwarmPatternBase(arg) {}

SwarmPatternMovingSphere::~SwarmPatternMovingSphere() = default;

bool SwarmPatternMovingSphere::init_(sead::Heap* heap) {
    return SwarmPatternBase::init_(heap);
}

void SwarmPatternMovingSphere::enter() {
    SwarmPatternBase::enter();
    if (auto* swarm = sead::DynamicCast<act::Swarm>(mActor)) {
        // The SInst parameter UseSubActorNum must be in [0, mUnits.size()]. It isn't clamped:
        // calc moves this prefix, while enter and leave fade the remaining units out and in.
        for (s32 i = *mUseSubActorNum; i < swarm->mUnits.size(); ++i) {
            if (auto* unit = swarm->mUnits[i]) {
                unit->mNoisedPos = sead::Vector3f::zero;
                unit->startFadeOut();
            }
        }
    }
    mTimer.reset(0.0f, 1.0f);
}

// NON_MATCHING: Axis loads and the matrix products are scheduled differently around the
// random draws. The draws still apply to X, Y and Z in order, even for a missing unit.
void SwarmPatternMovingSphere::calc() {
    SwarmPatternBase::calc();
    mTimer.update();
    auto* swarm = sead::DynamicCast<act::Swarm>(mActor);
    if (!swarm)
        return;

    const s32 count = *mUseSubActorNum;
    const f32 speed = *mCycleSpeed;
    const f32 radius = *mRadius;
    for (s32 i = 0; i < count; ++i) {
        const f32 angle = i * sead::Mathf::pi2() / count;
        auto axis = sead::Vector3f::ey;
        sead::rotateZ(&axis, angle);

        // Adjacent units traverse their orbits in opposite directions.
        const s32 direction = (i & 1) * 2 - 1;
        sead::Matrix33f rotation;
        rotation.makeR(axis * (direction * (angle + speed * mTimer.value)));
        auto pos = rotation * (sead::Vector3f::ez * radius);
        pos.x += sead::GlobalRandom::instance()->getF32Range(-0.1f, 0.1f);
        pos.y += sead::GlobalRandom::instance()->getF32Range(-0.1f, 0.1f);
        pos.z += sead::GlobalRandom::instance()->getF32Range(-0.1f, 0.1f);
        if (auto* unit = swarm->mUnits[i])
            unit->mNoisedPos = pos;
    }
}

void SwarmPatternMovingSphere::leave() {
    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Alive)) {
        if (auto* swarm = sead::DynamicCast<act::Swarm>(mActor)) {
            for (s32 i = *mUseSubActorNum; i < swarm->mUnits.size(); ++i) {
                if (auto* unit = swarm->mUnits[i])
                    unit->startFadeIn();
            }
        }
    }
    SwarmPatternBase::leave();
}

void SwarmPatternMovingSphere::loadParams() {
    SwarmPatternBase::loadParams();
    getS32(&mUseSubActorNum, "UseSubActorNum");
    getF32(&mRadius, "Radius");
    getF32(&mCycleSpeed, "CycleSpeed");
}

void SwarmPatternMovingSphere::setSwarmPattern(act::Swarm* swarm, f32 speed) {
    swarm->mMoveController.moveMode = 2;
    swarm->mMoveController.rotationMode = 2;
    swarm->mMoveController.speed = speed;
}

}  // namespace uking::behavior
