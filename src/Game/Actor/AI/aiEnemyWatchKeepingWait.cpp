#include "Game/Actor/AI/aiEnemyWatchKeepingWait.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

namespace {

constexpr const char* cStandbyChild = "待機";
constexpr const char* cSpinChild = "回転";
constexpr const char* cSlackingChild = "サボり";

/// Facing angle below which the wait does not bother spinning towards the home direction.
constexpr f32 cSpinAngleThresholdDeg = 3.0f;
/// Upper limit of the idle wait, in frames.
constexpr s32 cMaxIdleWaitFrames = 30;
/// Number of frames one swing of the spin lasts in either direction.
constexpr s32 cSpinSwingFrames = 4;
/// Distance from the actor to the target position handed over to the spin child.
constexpr f32 cSpinTargetDistance = 3.0f;
/// The idle chance is stored as a percentage, so the random value is scaled to [0, 100).
constexpr f32 cPercentScale = 100.0f;

}  // namespace

EnemyWatchKeepingWait::EnemyWatchKeepingWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyWatchKeepingWait::~EnemyWatchKeepingWait() = default;

bool EnemyWatchKeepingWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only - the compiler schedules the loads of the facing-direction
// components and of the idle parameters in a different order before the random call; the values,
// calls, control flow and code size are identical.
void EnemyWatchKeepingWait::enter_(ksys::act::ai::InlineParamPack* params) {
    mHasStartedIdle = false;

    auto* actor = mActor;
    sead::Matrix34f home_mtx;
    actor->getHomeMtx(&home_mtx);

    // Facing direction (column 2) of the actor and of its home position; the two are compared as
    // yaw angles further down.
    const f32 home_dir_x = home_mtx.m[0][2];
    const f32 home_dir_z = home_mtx.m[2][2];
    const f32 actor_dir_x = actor->getMtx().m[0][2];
    const f32 actor_dir_z = actor->getMtx().m[2][2];

    const s32 idle_frames =
        sead::GlobalRandom::instance()->getS32Range(*mIdleCheckMin_s, *mIdleCheckMax_s);
    // The period parameter is read as a float and truncated back to a frame count.
    mIdlePeriod = static_cast<s32>(static_cast<f32>(*mIdlePer_s));
    mIdleFrames = idle_frames;
    mStartIdle = false;
    mIdleTimer = static_cast<f32>(idle_frames);

    const f32 angle = sead::Mathf::roundAngle(sead::Mathf::atan2(actor_dir_x, actor_dir_z) -
                                              sead::Mathf::atan2(home_dir_x, home_dir_z));

    if (*mRotAngle_m <= 0.0f || *mWaitTime_m <= 0.0f) {
        // Without a valid spin configuration the wait only spins if the actor is not facing its
        // home direction already.
        if (sead::Mathf::abs(angle) < sead::Mathf::deg2rad(cSpinAngleThresholdDeg)) {
            mSpinStep = 0;
            mSpinDir = 1;
        } else {
            changeToSpin();
            return;
        }
    } else {
        // Start spinning from the step that leads back towards the home direction. The direction
        // is the sign of the step count packed into a single byte (-1 or 1).
        const s32 steps = static_cast<s32>(angle / *mRotAngle_m);
        mSpinDir = static_cast<s8>((steps >> 7) | 1);
        mSpinStep = static_cast<u8>(sead::Mathi::abs(steps));
    }

    changeToStandbyChild();
}

void EnemyWatchKeepingWait::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyWatchKeepingWait::changeToStandbyChild() {
    mSpinTimer = *mWaitTime_m;
    mIdleWaitTimer = sead::Mathi::min(static_cast<s32>(*mWaitTime_m * 0.5f), cMaxIdleWaitFrames);
    changeChild(cStandbyChild, nullptr);
}

// NON_MATCHING: codegen only - the compiler schedules the degree-to-radian multiplication and the
// address computation for the rotation argument slightly earlier than the original does; the
// values, calls, control flow and code size are identical.
void EnemyWatchKeepingWait::changeToSpin() {
    auto* actor = mActor;
    sead::Matrix34f home_mtx;
    actor->getHomeMtx(&home_mtx);

    // The spin rotates the home facing direction around the actor.
    sead::Vector3f front_dir;
    front_dir.x = home_mtx.m[0][2];
    front_dir.y = home_mtx.m[1][2];
    front_dir.z = home_mtx.m[2][2];
    sead::Vector3f target_pos;
    actor->getMtx().getTranslation(target_pos);

    // The step counter walks through one swing; the spin eases out before the swing ends and
    // starts over in the opposite direction afterwards.
    ++mSpinStep;
    s32 step = static_cast<s8>(mSpinStep);
    if (sead::Mathf::abs(static_cast<f32>(step)) >= static_cast<f32>(cSpinSwingFrames)) {
        mSpinStep = 0;
        mSpinDir = -mSpinDir;
        step = 0;
    }
    if (step > cSpinSwingFrames / 2)
        step = cSpinSwingFrames - step;

    const f32 spin_angle = mSpinDir * sead::Mathf::deg2rad(*mRotAngle_m) * step;
    sead::rotateY(&front_dir, spin_angle);

    target_pos += front_dir * cSpinTargetDistance;

    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(target_pos, "TargetPos", -1);
    changeChild(cSpinChild, &child_params);
}

// NON_MATCHING: codegen only - the reload of the idle timer after the timer update addresses the
// member through the object pointer with an offset instead of reusing the pointer that was passed
// to the update; the values, calls and control flow are identical.
void EnemyWatchKeepingWait::calc_() {
    if (!mHasStartedIdle && isCurrentChild(cStandbyChild)) {
        if (!mStartIdle && mIdlePeriod > 0) {
            ksys::Timer::update(&mIdleTimer, -1.0f);
            if (mIdleTimer <= 0.0f) {
                mStartIdle = sead::GlobalRandom::instance()->getF32() * cPercentScale <
                             static_cast<f32>(mIdlePeriod);
                if (!mStartIdle)
                    mIdleTimer = static_cast<f32>(mIdlePeriod);
            }
        }
        if (mStartIdle) {
            mHasStartedIdle = true;
            mStartIdle = false;
            mIdleTimer = static_cast<f32>(mIdleFrames);
        }
    }

    if (isCurrentChild(cStandbyChild) && mIdleWaitTimer > 0.0f)
        ksys::Timer::update(&mIdleWaitTimer, -1.0f);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild(cStandbyChild))
            changeToSpin();
        else
            changeToStandbyChild();
        return;
    }

    if (!child->isChangeable())
        return;

    if (!isCurrentChild(cStandbyChild))
        return;

    if (*mWaitTime_m > 0.0f && sead::Mathf::abs(*mRotAngle_m) > 0.0f) {
        ksys::Timer::update(&mSpinTimer, -1.0f);
        if (mSpinTimer < 0.0f) {
            changeToSpin();
            return;
        }

        if (mHasStartedIdle && mIdleWaitTimer <= 0.0f) {
            mHasStartedIdle = false;
            changeChild(cSlackingChild, nullptr);
        }
    }
}

void EnemyWatchKeepingWait::loadParams_() {
    getStaticParam(&mIdleCheckMin_s, "IdleCheckMin");
    getStaticParam(&mIdleCheckMax_s, "IdleCheckMax");
    getStaticParam(&mIdlePer_s, "IdlePer");
    getMapUnitParam(&mRotAngle_m, "RotAngle");
    getMapUnitParam(&mWaitTime_m, "WaitTime");
}

}  // namespace uking::ai
