#include "Game/Actor/actSwarmUnitBird.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadQuat.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmBodyLink.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

SwarmUnitBird::SwarmUnitBird() = default;

bool SwarmUnitBird::initModel(ksys::act::Actor* actor, sead::Heap* heap) {
    return SwarmUnitBase::initModel(actor, heap);
}

void SwarmUnitBird::reset() {
    SwarmUnitBase::reset();
    mCircleRadius = 30.0f;
    randomizeBankAngle();
    randomizePhase();
    resetWander();
}

void SwarmUnitBird::randomizePhase() {
    mPhase = sead::GlobalRandom::instance()->getF32() * sead::Mathf::pi2();
}

void SwarmUnitBird::resetWander() {
    mWanderTimer.reset(sead::GlobalRandom::instance()->getF32Range(150.0f, 450.0f));
    mHeightOffset =
        sead::GlobalRandom::instance()->getF32Range(mCircleRadius * -0.5f, mCircleRadius * 0.5f);
    mSpeed = sead::GlobalRandom::instance()->getF32Range(0.15f, 0.25f);
    mMode = Mode::Wander;
}

// NON_MATCHING: Two facing-matrix entries share a load, and the independent products
// of the bank rotation are scheduled differently before the in-place stores.
void SwarmUnitBird::calc() {
    mWanderTimer.update();
    if (mWanderTimer.value <= sead::Mathf::epsilon()) {
        switch (mMode) {
        case Mode::Wander:
            resetWander();
            break;
        case Mode::Flee:
            if (isHidden()) {
                release();
                return;
            }
            if (!isShrinking())
                startFadeOut();
            break;
        }
    }

    if (!isReleased()) {
        auto dir = mVelocity.mean;
        dir.normalize();
        if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
            sead::Matrix33f facing;
            ksys::util::makeDirMtx(facing, dir, sead::Vector3f::ey, false);
            sead::Matrix33f bank;
            bank.makeR({0.0f, 0.0f, mBankAngle});
            facing.setMul(facing, bank);
            setRotation(facing);
        }
    }
    SwarmUnitBase::calc();
}

void SwarmUnitBird::applyVelocity() {
    SwarmUnitBase::applyVelocity();
}

void SwarmUnitBird::randomizeBankAngle() {
    const f32 angle =
        (60.0f - mCircleRadius) + sead::GlobalRandom::instance()->getF32Range(-5.0f, 5.0f);
    mBankAngle = sead::Mathf::deg2rad(sead::Mathf::clamp(angle, 3.0f, 60.0f));
}

namespace {

// Height and bank use a bounded step per update; only the angular phase is time scaled.
f32 approach(f32 current, f32 target, f32 rate, f32 max_step, f32 min_step) {
    const f32 diff = target - current;
    const f32 distance = sead::Mathf::abs(diff);
    if (distance <= min_step)
        return target;
    if (distance * rate > max_step)
        return current + (diff < 0.0f ? -max_step : max_step);
    if (distance * rate < min_step)
        return current + (diff < 0.0f ? -min_step : min_step);
    return current + diff * rate;
}

// When fleeing, turn from the current forward axis by at most ten degrees per update.
void limitFleeTurn(sead::Vector3f* dir, const sead::Vector3f& forward) {
    const f32 dot = dir->dot(forward);
    if (dot + 1.0f <= sead::Mathf::epsilon())
        return;

    const f32 limit = sead::Mathf::deg2rad(10.0f);
    const f32 cos_limit = sead::Mathf::cos(limit);
    const auto axis = forward.cross(*dir);
    f32 scale;
    f32 w;
    if (dot < cos_limit) {
        const f32 sin_angle = sead::Mathf::sqrt(1.0f - dot * dot);
        const f32 s = sead::Mathf::sqrt(2.0f * (1.0f + cos_limit));
        scale = (sead::Mathf::sin(limit) / sin_angle) * (1.0f / s);
        w = s * 0.5f;
    } else {
        const f32 s = sead::Mathf::sqrt(2.0f * (1.0f + dot));
        scale = 1.0f / s;
        w = s * 0.5f;
    }
    sead::Quatf turn;
    turn.set(w, axis.x * scale, axis.y * scale, axis.z * scale);
    dir->setRotated(turn, forward);
    dir->normalize();
}

}  // namespace

// NON_MATCHING: The signed minimum step uses exchanged table and index registers.
// The radius and pattern Z loads are reordered around the trigonometric lookups.
void SwarmUnitBird::updateCircleTarget() {
    if (isReleased())
        return;

    ksys::VFR::add(&mPhase, mSpeed / mCircleRadius);
    const f32 period = sead::Mathf::pi2();
    mPhase -= sead::Mathf::floor(mPhase * (1.0f / period)) * period;
    if (mPhase >= period)
        mPhase = 0.0f;

    const u32 angle = u32(static_cast<s64>(mPhase * (0x80000000u / sead::Mathf::pi())));
    f32 y = mPatternPos.y + mHeightOffset;
    if (sead::Mathf::abs(y - mNoisedPos.y) > 0.02f)
        y = approach(mNoisedPos.y, y, 0.16f, mSpeed * 0.5f, 0.02f);
    mNoisedPos.set(mPatternPos.x + mCircleRadius * sead::Mathf::cosIdx(angle), y,
                   mPatternPos.z + mCircleRadius * sead::Mathf::sinIdx(angle));
}

// NON_MATCHING: The world-space Z transformation is scheduled before the X and Y deltas.
// The same turn limit, bank interpolation and velocity cap use different registers.
void SwarmUnitBird::steerTowardTarget() {
    if (isReleased())
        return;

    auto dir = mActor->getMtx() * mNoisedPos - mLocalMtx.getTranslation();
    const f32 distance = dir.normalize();
    if (mMode == Mode::Flee) {
        limitFleeTurn(&dir, mLocalMtx.getBase(2));
        mBankAngle = approach(mBankAngle, 0.0f, 0.1f, 2.0f, 0.01f);
    }

    auto velocity = mSpeed * dir;
    if (velocity.squaredLength() > distance * distance) {
        const f32 length = velocity.length();
        if (length > 0.0f)
            velocity *= distance / length;
    }
    mVelocity.lerp(velocity, mSubAccRate);
}

void SwarmUnitBird::release() {
    SwarmUnitBase::release();
    auto& bodies = static_cast<Swarm*>(mActor)->mTargetBodies;
    for (s32 i = 0; i < bodies.size(); ++i) {
        if (bodies[i].mMotion.unit == this) {
            detachSwarmBodyFromUnit(&bodies[i]);
            break;
        }
    }
}

void SwarmUnitBird::startFlee(const sead::Vector3f& source) {
    mSpeed = 0.3f;
    mWanderTimer.reset(120.0f);
    mMode = Mode::Flee;

    const auto center = mActor->getMtx().getTranslation();
    const auto pos = mLocalMtx.getTranslation();
    auto offset = pos - source;
    offset.y = 0.0f;
    const f32 length = offset.length();
    if (length > 0.0f)
        offset *= 50.0f / length;
    else
        offset = mLocalMtx.getBase(2) * 50.0f;
    offset.y = 5.0f;
    mNoisedPos = pos + offset - center;
}

}  // namespace uking::act
