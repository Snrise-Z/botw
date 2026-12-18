#include "Game/Actor/Action/actionSwarmLevelFlyMove.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

// NON_MATCHING: instruction scheduling. The same stores of the same member initialisers are
// emitted, but the material animation name's pointers are stored before the zero-initialised timer,
// move vector and move timer range instead of after them, and the sensor timer's rate is stored
// before its counter instead of after it.
SwarmLevelFlyMove::SwarmLevelFlyMove(const InitArg& arg) : LevelFlyMoveBase(arg) {}

SwarmLevelFlyMove::~SwarmLevelFlyMove() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool SwarmLevelFlyMove::init_(sead::Heap* heap) {
    return LevelFlyMoveBase::init_(heap);
}

void SwarmLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    LevelFlyMoveBase::enter_(params);

    auto* swarm = sead::DynamicCast<uking::act::Swarm>(mActor);
    if (!swarm || *mSubAccRateMin_s > *mSubAccRateMax_s) {
        setFailed();
        return;
    }

    mMoveVec = sead::Vector3f::zero;
    mMoveTimerMin = 5;
    mMoveTimerMax = 5;
    mMoveTimer = 5.0f;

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

void SwarmLevelFlyMove::leave_() {
    LevelFlyMoveBase::leave_();
}

void SwarmLevelFlyMove::loadParams_() {
    LevelFlyMoveBase::loadParams_();
    getStaticParam(&mIgnoreSensorTime_s, "IgnoreSensorTime");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mMaterialAnimFrame_s, "MaterialAnimFrame");
    getStaticParam(&mMaterialAnimName_s, "MaterialAnimName");
}

// NON_MATCHING: register allocation. The compiler keeps the action's own pointer and the actor
// pointer in opposite callee-saved registers; every load, store, call and branch is identical.
void SwarmLevelFlyMove::calc_() {
    LevelFlyMoveBase::calc_();

    auto* actor = mActor;
    sead::Vector3f move_vec;
    s32 num_collisions = 0;
    const bool is_valid = uking::act::updateSwarmMembersMoveDefaultMaybe(
        actor, &move_vec, &mMoveVec, &num_collisions, false, *mXZSpeed_s);

    f32& timer = mMoveTimer;
    if (num_collisions != 0) {
        s32 duration = mMoveTimerMin;
        if (mMoveTimerMin != mMoveTimerMax)
            duration = sead::GlobalRandom::instance()->getS32Range(mMoveTimerMin, mMoveTimerMax);
        timer = static_cast<f32>(duration);
    } else {
        ksys::Timer::update(&timer, -1.0f);
    }

    if (timer <= 0.0f)
        mMoveVec = sead::Vector3f::zero;
    else
        mMoveVec = move_vec;

    const sead::Matrix34f& mtx = actor->getMtx();
    const f32 actor_x = mtx.m[0][3];
    const f32 actor_z = mtx.m[2][3];

    sead::Vector3f target_pos;
    getTargetPos(&target_pos);

    sead::Vector3f dir(target_pos.x - actor_x, 0.0f, target_pos.z - actor_z);
    dir.normalize();

    sead::Vector3f front_dir;
    uking::action::getActorFrontOnGravityPlane(&front_dir, actor);

    if (isWithinHorizontalFinRadius() || dir.dot(front_dir) >= 0.70710677f) {
        if (!is_valid && mSensorTimer.value >= static_cast<f32>(*mIgnoreSensorTime_s)) {
            setFailed();
            return;
        }

        // The original repeats this pair here and after the if statement, even though the first
        // copy already leaves the function through the return below.
        mSensorTimer.update();
        uking::act::rotateSwarmUnitsUpToVelocity(actor, sead::Vector3f::ey);
        return;
    }

    mSensorTimer.update();
    uking::act::rotateSwarmUnitsUpToVelocity(actor, sead::Vector3f::ey);
}

// NON_MATCHING: register allocation and instruction scheduling. The compiler keeps the XZ speed
// limit and the 0.1 factor in opposite registers and stores the speed limit's copy for the chase
// before multiplying it instead of after it; the chased value and the calls are identical.
void SwarmLevelFlyMove::updateMoveSpeed(f32 target_speed, ksys::VFRValue* speed,
                                        const sead::Vector3f& front_dir,
                                        const sead::Vector3f& target_dir) {
    if (!speed)
        return;

    // The rotation from the front direction to the target direction is not used by this move.
    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, target_dir, sead::Vector3f::ey);

    const f32 xz_speed = *mXZSpeed_s;
    speed->chase(xz_speed, xz_speed * 0.1f);
    speed->updateStats();
}

}  // namespace uking::action
