#include "Game/Actor/AI/aiLynelRoam.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

namespace {

f32 randomInterval(s32 min, s32 max) {
    const u32 offset = sead::GlobalRandom::instance()->getU32(u32(max) - u32(min));
    return static_cast<f32>(s32(u32(min) + offset));
}

}  // namespace

LynelRoam::LynelRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelRoam::~LynelRoam() = default;

bool LynelRoam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the target and the fallback front vector occupy opposite stack slots.
void LynelRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 no_move_time = *mNoSpAttackMoveTime_s;
    mNoSpAttackMoveTimeMin = no_move_time;
    mNoSpAttackMoveTimeMax = no_move_time;
    mNoSpAttackMoveTime = static_cast<f32>(no_move_time);
    mFreeTimer.reset(randomInterval(*mFreeIntervalMin_s, *mFreeIntervalMax_s));
    mNoMoveTimer.reset(static_cast<f32>(*mNoMoveTime_s));

    sead::Vector3f target;
    if (!findClearRoamDir(&target)) {
        sead::Vector3f front;
        action::getActorFrontOnGravityPlane(&front, mActor);
        if (!findClearDirNear(&target, front)) {
            changeChild("待機", nullptr);
            return;
        }
    }
    changeToMove(target);
}

// NON_MATCHING: the compiler shares the first clear path's position copy with the later
// successes rather than emitting a separate copy for it in the unrolled loop.
bool LynelRoam::findClearRoamDir(sead::Vector3f* target) {
    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f front;
    action::getActorFrontOnGravityPlane(&front, mActor);
    const f32 step = sead::Mathf::deg2rad(120.0f);
    auto dir = front;
    sead::rotateY(&dir, sead::GlobalRandom::instance()->getF32() * step);
    for (s32 i = 0; i < 3; ++i) {
        sead::Vector3f end;
        const bool clear = act::checkNavMeshLineOfSightFromActorAlongDir(
            mActor, dir, &end, -1, *mTargetDistMax_s, -1.0f, -1.0f, -1.0f);
        // A blocked path is usable if the reachable portion is long enough.
        const auto delta = end - pos;
        if (clear ||
            delta.x * delta.x + delta.z * delta.z >= sead::Mathf::square(*mTargetDistMin_s)) {
            *target = end;
            return true;
        }
        sead::rotateY(&dir, step);
    }
    return false;
}

void LynelRoam::changeToMove(const sead::Vector3f& target) {
    if (!isCurrentChild("移動"))
        mMoveTimer.reset(randomInterval(*mMoveIntervalMin_s, *mMoveIntervalMax_s));

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("移動", &pack);
}

bool LynelRoam::isPlayerBehindWithinRange() const {
    ksys::act::ActorLinkConstDataAccess player;
    ksys::act::acquireActor(&act::PlayerInfo::getSomeProcLink(), &player);
    auto dir = player.getActorMtx().getTranslation() - mActor->getMtx().getTranslation();
    dir.y = 0.0f;
    if (dir.normalize() > *mSpAttackServiceDist_s)
        return false;
    return dir.dot(-mActor->getMtx().getBase(2)) >= sead::Mathf::cos(*mSpAttackServiceAngle_s);
}

// NON_MATCHING: the target is above the parameter pack on the stack here, rather than below
// it. This changes the addressing of the target and the rotated fallback direction.
void LynelRoam::changeToRotateChild() {
    sead::Vector3f target;
    if (!findClearRoamDir(&target)) {
        sead::Vector3f front;
        action::getActorFrontOnGravityPlane(&front, mActor);
        const s32 side = s32(sead::GlobalRandom::instance()->getU32() & 2) - 1;
        sead::rotateY(&front, side * sead::Mathf::deg2rad(40.0f));
        target = mActor->getMtx().getTranslation() + front;
    }
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("回転", &pack);
}

// NON_MATCHING: the target follows both direction temporaries on the stack instead of
// preceding them. Both front queries still precede their respective direction searches.
bool LynelRoam::tryChangeToMoveInAnyClearDir() {
    sead::Vector3f target;
    if (!findClearRoamDir(&target)) {
        sead::Vector3f front;
        action::getActorFrontOnGravityPlane(&front, mActor);
        if (!findClearDirNear(&target, front)) {
            action::getActorFrontOnGravityPlane(&front, mActor);
            if (!findClearDirNear(&target, -front))
                return false;
        }
    }
    changeToMove(target);
    return true;
}

// NON_MATCHING: the direction and target temporaries are addressed relative to the frame
// pointer here instead of at the bottom of the stack frame.
void LynelRoam::changeToRotateTowardHomeChild() {
    const auto pos = mActor->getMtx().getTranslation();
    auto dir = *mCentralPos_d - pos;
    dir.y = 0.0f;
    if (dir.x * dir.x + dir.z * dir.z < 1.0f)
        dir.normalize();
    const f32 angle = sead::GlobalRandom::instance()->getF32Range(-1.0f, 1.0f);
    sead::rotateY(&dir, angle * sead::Mathf::deg2rad(30.0f));
    const auto target = pos + dir;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("回転", &pack);
}

// NON_MATCHING: the forward and reverse searches share a call site here. The original also
// has a separate timer reset for each successful search; all three use the same reset here.
void LynelRoam::repathOnTimer() {
    if (!(mRepathTimer.value <= sead::Mathf::epsilon())) {
        mRepathTimer.update();
        return;
    }

    const auto distance_to_home_sq = [this] {
        const auto delta = mActor->getMtx().getTranslation() - *mCentralPos_d;
        return delta.x * delta.x + delta.z * delta.z;
    };
    sead::Vector3f target;
    if (distance_to_home_sq() > sead::Mathf::square(*mTerritory_s)) {
        if (!pickRoamDirTowardHome(&target))
            return;
    } else {
        sead::Vector3f front;
        action::getActorFrontOnGravityPlane(&front, mActor);
        auto home_dir = *mCentralPos_d - mActor->getMtx().getTranslation();
        home_dir.y = 0.0f;
        home_dir.normalize();
        const bool facing_away =
            home_dir.dot(-front) >= sead::Mathf::cos(sead::Mathf::deg2rad(30.0f));
        const bool reverse =
            facing_away && !(distance_to_home_sq() <= sead::Mathf::square(*mTerritory_s * 0.5f));
        action::getActorFrontOnGravityPlane(&front, mActor);
        if (!findClearDirNear(&target, reverse ? -front : front))
            return;
    }
    mRepathTimer.reset(static_cast<f32>(*mRepathTime_s));
    changeToMove(target);
}

bool LynelRoam::findClearDirNear(sead::Vector3f* target, const sead::Vector3f& dir) {
    // All three draws are made before the first LOS test, even when the first direction works.
    const auto jitter = [] {
        const f32 limit = sead::Mathf::deg2rad(10.0f);
        return sead::GlobalRandom::instance()->getF32Range(-limit, limit);
    };
    const f32 side_angle = sead::Mathf::deg2rad(45.0f);
    const f32 angles[] = {jitter(), jitter() + side_angle, jitter() - side_angle};
    for (const f32 angle : angles) {
        auto candidate = dir;
        sead::rotateY(&candidate, angle);
        sead::Vector3f end;
        if (act::checkNavMeshLineOfSightFromActorAlongDir(
                mActor, candidate, &end, -1, *mTargetDistMax_s,
                *mTargetDistMax_s - *mTargetDistMin_s, -1.0f, -1.0f)) {
            *target = end;
            return true;
        }
    }
    return false;
}

void LynelRoam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelRoam::loadParams_() {
    getStaticParam(&mFreeIntervalMin_s, "FreeIntervalMin");
    getStaticParam(&mFreeIntervalMax_s, "FreeIntervalMax");
    getStaticParam(&mFreePer_s, "FreePer");
    getStaticParam(&mMoveIntervalMin_s, "MoveIntervalMin");
    getStaticParam(&mMoveIntervalMax_s, "MoveIntervalMax");
    getStaticParam(&mNoMoveTime_s, "NoMoveTime");
    getStaticParam(&mNoSpAttackMoveTime_s, "NoSpAttackMoveTime");
    getStaticParam(&mSpAttackServiceTime_s, "SpAttackServiceTime");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTerritory_s, "Territory");
    getStaticParam(&mTargetDistMin_s, "TargetDistMin");
    getStaticParam(&mTargetDistMax_s, "TargetDistMax");
    getStaticParam(&mSpAttackServiceDist_s, "SpAttackServiceDist");
    getStaticParam(&mSpAttackServiceAngle_s, "SpAttackServiceAngle");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

}  // namespace uking::ai
