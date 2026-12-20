#include "Game/Actor/Action/actionBowChildArrowRain.h"

#include <cstring>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

// NON_MATCHING: pure codegen difference. The zero-initialisation stores and the argument setup of
// the two memset calls are scheduled in a different order and the start of the shot info array is
// recomputed for the second call instead of being kept around, so the function ends up one
// instruction shorter; the same bytes are zeroed with the same values.
BowChildArrowRain::BowChildArrowRain(const InitArg& arg) : ksys::act::ai::Action(arg) {
    std::memset(mShotInfos, 0, sizeof(mShotInfos));
}

BowChildArrowRain::~BowChildArrowRain() = default;

bool BowChildArrowRain::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool BowChildArrowRain::isChangeable() const {
    return mState != State::Opening && mState != State::Finished;
}

void BowChildArrowRain::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = State::Moving;
    mMoveAngle = 0;
    mRotateAngle = static_cast<f32>(*mID_d) * 0.01f;

    for (s32 i = 0; i < cNumRainArrows; ++i)
        mArrowLaunchTimers[i] = 0;
    for (auto& state : mChildArrowStates)
        state = ChildArrowState{};

    mToTargetTimer.reset(*mToTargetTime_s);
    mIsReflectStarted = false;
    mIsChildArrowHit = false;
    mIsToTargetTimeEnded = false;

    mChildDeviceIdx = *mID_d;

    mRandomRadius = sead::GlobalRandom::instance()->getF32();
    mRandomHeight = sead::GlobalRandom::instance()->getF32Range(-5.0f, 5.0f);
}

void BowChildArrowRain::leave_() {
    ksys::act::ai::Action::leave_();
}

void BowChildArrowRain::loadParams_() {
    getStaticParam(&mRainMax_s, "RainMax");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveHeight_s, "MoveHeight");
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mMoveCountNum_s, "MoveCountNum");
    getStaticParam(&mMoveRange_s, "MoveRange");
    getStaticParam(&mMoveOffsetBase_s, "MoveOffsetBase");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mRotateStepMax_s, "RotateStepMax");
    getStaticParam(&mAngleToTarget_s, "AngleToTarget");
    getStaticParam(&mTargetOffsetBase_s, "TargetOffsetBase");
    getStaticParam(&mRainScale_s, "RainScale");
    getStaticParam(&mToTargetTime_s, "ToTargetTime");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mIsIgnoreHightOffset_d, "IsIgnoreHightOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

void BowChildArrowRain::calc_() {
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    sead::Vector3f dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();
    dir.normalize();

    // The rain area is placed perpendicular to the direction from the actor to the target.
    sead::Matrix33f rot;
    rot.makeR(sead::Vector3f(0.0f, -sead::Mathf::piHalf(), 0.0f));
    dir *= rot;

    updateChildArrowApproachFlags();

    sead::Vector3f pos;
    for (s32 i = 0; i < cNumRainArrows; ++i) {
        if (mArrowLaunchTimers[i] == 0)
            continue;

        if (--mArrowLaunchTimers[i] != 0)
            continue;

        if (!getNextLiveChildDevicePos(&pos)) {
            mArrowLaunchTimers[i] = 20;
            continue;
        }

        launchChildArrow(pos, i);
        mChildArrowStates[i] = ChildArrowState{false, true};
    }

    uking::act::rotateMtx33YAxisTowardsDirEased(&mRotationMtx, dir, 0.66f, 0.36f, 0.001f);

    switch (mState) {
    case State::Moving:
        mMoveSpeed += (*mMoveSpeed_s - mMoveSpeed) * 0.33f;
        calcMovePos(&pos);
        updateBodyTransform(pos, true);
        break;
    case State::Opening:
        mMoveSpeed += (0.04f - mMoveSpeed) * 0.1f;
        calcMovePos(&pos);
        updateBodyTransform(pos, true);
        reflectChildArrows();
        mOpenTimer.update();
        if (mOpenTimer.value <= sead::Mathf::epsilon()) {
            mOpenPos = pos;
            mState = State::Finished;
        }
        break;
    case State::Finished:
        updateBodyTransform(sead::Vector3f::zero, false);
        reflectChildArrows();
        if (mIsChildArrowHit) {
            if (mIsToTargetTimeEnded) {
                if (areAllChildArrowsGone())
                    setFinished();
            } else {
                mToTargetTimer.update();
                if (mToTargetTimer.value <= sead::Mathf::epsilon())
                    mIsToTargetTimeEnded = true;
            }
        }
        break;
    }
}

// NON_MATCHING: pure codegen difference. The original evaluates the length of the child's velocity
// a second time after the if/else and discards the result, which also keeps more values live
// across the branch; the value that is compared, the flags that are written and the calls are
// identical.
void BowChildArrowRain::updateChildArrowApproachFlags() {
    if (!mParentActor_d)
        return;

    auto* boss = sead::DynamicCast<uking::act::SiteBoss>(
        sead::DynamicCast<ksys::act::Actor>(mParentActor_d->getProc(nullptr, nullptr)));
    if (!boss)
        return;

    for (s32 i = 0; i < SiteBossChildActors::cNumArrowRainChildren; ++i) {
        auto& state = mChildArrowStates[i];
        if (state.mIsNewlyApproaching)
            state.mIsNewlyApproaching = false;

        auto* link = boss->mChildActors.getArrowRainChildLink(i);
        if (!link->hasProcInCalcState())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);

        const sead::Vector3f child_pos = accessor.getActorMtx().getTranslation();
        const sead::Vector3f& child_vel = ksys::act::acc::getVelocity(accessor);
        const sead::Vector3f delta = mActor->getMtx().getTranslation() - (child_pos + child_vel);
        const f32 speed = child_vel.length();

        if (delta.squaredLength() < speed * speed) {
            if (!state.mIsApproaching)
                state.mIsNewlyApproaching = true;
            state.mIsApproaching = true;
        } else {
            state.mIsApproaching = false;
        }
    }
}

// NON_MATCHING: pure codegen difference. The start of the child actor table and the returned flag
// are kept in different places and two of the three stores that copy the position are merged into
// one wider store; the values written, the conditions and the returned value are identical.
bool BowChildArrowRain::getNextLiveChildDevicePos(sead::Vector3f* out_pos) {
    if (!mParentActor_d)
        return false;

    auto* boss = sead::DynamicCast<uking::act::SiteBoss>(
        sead::DynamicCast<ksys::act::Actor>(mParentActor_d->getProc(nullptr, nullptr)));
    if (!boss)
        return false;

    auto& children = boss->mChildActors;

    const s32 id = *mID_d;
    const s32 step = (id & 1) ? -1 : 1;
    const s32 index = children.findNextLiveChildDeviceIdx(mChildDeviceIdx, step, id);
    mChildDeviceIdx = index;

    const s32 link_index =
        static_cast<u32>(index) < SiteBossChildActors::cNumChildDevices ? index : 0;
    auto& link = children.mChildDeviceLinks[link_index];
    if (!link.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    if (!accessor.isStateCalc())
        return false;

    *out_pos = accessor.getActorMtx().getTranslation();
    return true;
}

// NON_MATCHING: pure codegen difference. The position of the action's actor is kept as float
// values instead of as raw words, which changes how the translation of the transform is stored
// and which values stay live across the calls, so the stack frame is a little larger; the calls,
// the message order and the values passed to setProperties are identical.
void BowChildArrowRain::launchChildArrow(const sead::Vector3f& pos, s32 index) {
    if (!mParentActor_d)
        return;

    auto* boss = sead::DynamicCast<uking::act::SiteBoss>(
        sead::DynamicCast<ksys::act::Actor>(mParentActor_d->getProc(nullptr, nullptr)));
    if (!boss)
        return;

    // The first four arrow rain children are reserved, and every instance of the action uses its
    // own group of four children on top of that.
    auto* link = boss->mChildActors.getArrowRainChildLink(4 + index + *mID_d * 4);
    // Do not launch another arrow into a child that still has one.
    if (link->hasProcInCalcState())
        return;

    if (mActor->getPhysics() == nullptr)
        return;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = pos;
    dir -= actor_pos;
    dir.normalize();

    sead::Matrix33f rot;
    ksys::util::makeDirMtx(rot, dir, sead::Vector3f::ey, false);

    sead::Vector3f scale = sead::Vector3f::ones;
    scale *= *mRainScale_s;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);

    const sead::Matrix34f mtx(rot, actor_pos);

    const f32 speed = sead::GlobalRandom::instance()->getF32Range(0.4f, 0.8f) * 0.1f;
    sead::Vector3f velocity = dir;
    velocity *= speed;

    accessor.setProperties(mtx, &velocity, nullptr, &scale, false, 2, -1);
}

}  // namespace uking::action
