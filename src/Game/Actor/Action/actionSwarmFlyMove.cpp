#include "Game/Actor/Action/actionSwarmFlyMove.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

SwarmFlyMove::SwarmFlyMove(const InitArg& arg) : FlyMoveBase(arg) {}

SwarmFlyMove::~SwarmFlyMove() = default;

bool SwarmFlyMove::init_(sead::Heap* heap) {
    return FlyMoveBase::init_(heap);
}

void SwarmFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyMoveBase::enter_(params);

    auto* swarm = sead::DynamicCast<uking::act::Swarm>(mActor);
    if (!swarm || *mSubAccRateMin_s > *mSubAccRateMax_s) {
        setFailed();
        return;
    }

    mMoveVec = sead::Vector3f::zero;
    mMoveTimerMin = 5;
    mMoveTimerMax = 5;
    mMoveTimer = 5.0f;

    FlyMoveBase::getTargetPosWithHeightOffset(&mTargetPos);
    FlyMoveBase::getDirAndDistToTarget(&mDirToTarget, &mDistToTarget);

    uking::act::setSwarmUnitsRandomAccRate(swarm, *mSubAccRateMin_s, *mSubAccRateMax_s);

    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        if (auto* unit = swarm->mUnits[i]) {
            unit->mSubAccRate =
                sead::GlobalRandom::instance()->getF32Range(*mSubAccRateMin_s, *mSubAccRateMax_s);
        }
    }

    mSensorTimer.reset(0.0f, 1.0f);

    if (mIsSetMaterialAnim && !mMaterialAnimName_s.isEmpty())
        uking::act::setAllSwarmUnitsMaterialAnim(swarm, *mMaterialAnimFrame_s, mMaterialAnimName_s);
}

void SwarmFlyMove::leave_() {
    FlyMoveBase::leave_();
}

void SwarmFlyMove::loadParams_() {
    FlyMoveBase::loadParams_();
    getStaticParam(&mIgnoreSensorTime_s, "IgnoreSensorTime");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mMaterialAnimFrame_s, "MaterialAnimFrame");
    getStaticParam(&mMaterialAnimName_s, "MaterialAnimName");
}

void SwarmFlyMove::calc_() {
    FlyMoveBase::calc_();
    if (!updateMoveTarget())
        setFailed();
}

// NON_MATCHING: codegen only. The same calls, comparisons, arithmetic and stores are emitted, but
// the compiler keeps the chased vectors' components in different registers and interleaves their
// loads and stores differently, and it uses the ordered variant of the floating-point comparison
// for the move timer. The resulting member values are identical.
bool SwarmFlyMove::updateMoveTarget() {
    auto* actor = mActor;
    sead::Vector3f move_vec;
    s32 num_collisions = 0;
    const bool is_valid = uking::act::updateSwarmMembersMoveDefaultMaybe(
        actor, &move_vec, &mMoveVec, &num_collisions, false, *mSpeed_s);

    f32& timer = mMoveTimer;
    if (num_collisions != 0) {
        s32 duration = mMoveTimerMin;
        if (mMoveTimerMin != mMoveTimerMax)
            duration = sead::GlobalRandom::instance()->getS32Range(mMoveTimerMin, mMoveTimerMax);
        timer = static_cast<f32>(duration);
    } else {
        ksys::Timer::update(&timer, -1.0f);
    }

    if (timer > 0.0f)
        mMoveVec = move_vec;
    else
        mMoveVec = sead::Vector3f::zero;

    if (!is_valid && mSensorTimer.value >= static_cast<f32>(*mIgnoreSensorTime_s))
        return false;

    mSensorTimer.update();
    uking::act::rotateSwarmUnitsFrontToVelocity(actor, sead::Vector3f::ey);

    sead::Vector3f target_pos;
    FlyMoveBase::getTargetPosWithHeightOffset(&target_pos);
    target_pos += move_vec;
    ksys::util::lerp(&mTargetPos, mTargetPos, target_pos, 0.2f);

    f32 dist;
    sead::Vector3f dir;
    FlyMoveBase::getDirAndDistToTarget(&dir, &dist);
    mDistToTarget = dist;

    if (!move_vec.equals(sead::Vector3f(0.0f, 0.0f, 0.0f), 0.001f)) {
        dir += move_vec;
        dir.normalize();
        ksys::util::lerp(&mDirToTarget, mDirToTarget, dir, 0.01f);
    } else {
        ksys::util::lerp(&mDirToTarget, mDirToTarget, dir, 1.0f);
    }

    return true;
}

// NON_MATCHING: codegen only. The same component copies are emitted, but the original copies the z
// component first and then the x and y components as a pair, while the compiler orders the copies
// differently here. The resulting values are identical.
void SwarmFlyMove::getTargetPosWithHeightOffset(sead::Vector3f* out) {
    if (!out)
        return;

    out->set(mTargetPos.x, mTargetPos.y, mTargetPos.z);
}

// NON_MATCHING: codegen only. The same component copies are emitted, but the original copies the z
// component first and then the x and y components as a pair, while the compiler orders the copies
// differently here. The resulting values are identical.
void SwarmFlyMove::getDirAndDistToTarget(sead::Vector3f* dir, f32* dist) {
    if (dir)
        dir->set(mDirToTarget.x, mDirToTarget.y, mDirToTarget.z);

    if (dist)
        *dist = mDistToTarget;
}

}  // namespace uking::action
