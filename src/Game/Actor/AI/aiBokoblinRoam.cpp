#include "Game/Actor/AI/aiBokoblinRoam.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

namespace {

f32 randomInterval(s32 min, s32 max) {
    // Equal endpoints still consume a random number.
    const u32 offset = sead::GlobalRandom::instance()->getU32(u32(max) - u32(min));
    return static_cast<f32>(s32(u32(min) + offset));
}

}  // namespace

BokoblinRoam::BokoblinRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BokoblinRoam::~BokoblinRoam() = default;

void BokoblinRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    mPauseFreeTimer = false;
    mHasTurned = false;
    mFreeTimer.reset(randomInterval(*mFreeIntervalMin_s, *mFreeIntervalMax_s));
    mMoveTimer.reset(randomInterval(*mMoveIntervalMin_s, *mMoveIntervalMax_s));
    const s32 service_time = *mSpAttackServiceTime_s;
    mSpAttackServiceTimeMin = service_time;
    mSpAttackServiceTimeMax = service_time;
    mSpAttackServiceTime = static_cast<f32>(service_time);
    changeChild("待機", nullptr);
}

bool BokoblinRoam::isPlayerBehindWithinRange() const {
    ksys::act::ActorLinkConstDataAccess player;
    ksys::act::acquireActor(&act::PlayerInfo::getSomeProcLink(), &player);
    auto dir = player.getActorMtx().getTranslation() - mActor->getMtx().getTranslation();
    dir.y = 0.0f;
    if (dir.normalize() > *mSpAttackServiceDist_s)
        return false;
    return dir.dot(-mActor->getMtx().getBase(2)) >= sead::Mathf::cos(*mSpAttackServiceAngle_s);
}

void BokoblinRoam::changeToSearchChild() {
    mFreeTimer.reset(randomInterval(*mFreeIntervalMin_s, *mFreeIntervalMax_s));
    changeChild("索敵", nullptr);
}

// NON_MATCHING: keeping the rotated direction and the target in separate locals uses an
// extra stack slot. The target passed to the navigation check and the child is the same.
BokoblinRoam::MoveResult BokoblinRoam::changeToMoveChild(bool skip_checks) {
    mPauseFreeTimer = false;
    mMoveTimer.reset(randomInterval(*mMoveIntervalMin_s, *mMoveIntervalMax_s));

    auto dir = mActor->getMtx().getBase(2);
    const f32 angle_limit = sead::Mathf::deg2rad(25.0f);
    sead::rotateY(&dir, sead::GlobalRandom::instance()->getF32Range(-angle_limit, angle_limit));
    const f32 distance =
        sead::GlobalRandom::instance()->getF32Range(*mTargetDistMin_s, *mTargetDistMax_s);
    const auto target = mActor->getMtx().getTranslation() + dir * distance;
    if (!skip_checks) {
        if (!act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, mActor, target, nullptr,
                                                             -1))
            return MoveResult::Blocked;

        auto to_center = *mCentralPos_d - mActor->getMtx().getTranslation();
        if (to_center.normalize() > *mTerritory_s * 2.0f / 3.0f &&
            !(to_center.dot(mActor->getMtx().getBase(2)) >=
              sead::Mathf::cos(sead::Mathf::deg2rad(60.0f))))
            return MoveResult::TurnTowardCenter;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("移動", &pack);
    return MoveResult::Moving;
}

bool BokoblinRoam::isObstacleAhead() const {
    if (*mTurnCheckDist_s < 0.0f || *mTurnCheckHeight_s < 0.0f)
        return false;

    sead::Vector3f front;
    mActor->getMtx().getBase(front, 2);
    front.normalize();
    sead::Vector3f start;
    mActor->getMtx().getTranslation(start);
    auto end = start + front * *mTurnCheckDist_s;
    start.y += *mTurnCheckHeight_s;
    end.y += *mTurnCheckHeight_s;
    return act::rayCastSimple(start, end, nullptr, nullptr, nullptr, 0.5f);
}

// NON_MATCHING: the original loads the front column before the translation. Here the loads
// are reversed, with the operands of each position-minus-front subtraction in different registers.
void BokoblinRoam::changeToTurnChild() {
    mFreeTimer.reset(randomInterval(*mFreeIntervalMin_s, *mFreeIntervalMax_s));
    mHasTurned = true;
    ksys::act::ai::InlineParamPack pack;
    const auto& mtx = mActor->getMtx();
    pack.addVec3(mtx.getTranslation() - mtx.getBase(2), "TargetPos", -1);
    changeChild("回転", &pack);
}

// NON_MATCHING: the original adds the actor position separately after the ray test and after
// the center-facing turn. The compiler shares that addition here and lays out the turn paths
// differently, without changing which random draws or ray test each path performs.
void BokoblinRoam::changeToRotateChild(bool toward_center) {
    mFreeTimer.reset(randomInterval(*mFreeIntervalMin_s, *mFreeIntervalMax_s));
    mHasTurned = true;
    ksys::act::ai::InlineParamPack pack;
    const auto random_turn = [] {
        return sead::GlobalRandom::instance()->getF32Range(sead::Mathf::deg2rad(25.0f),
                                                           sead::Mathf::deg2rad(45.0f));
    };

    sead::Vector3f dir;
    if (toward_center) {
        dir = *mCentralPos_d - mActor->getMtx().getTranslation();
        const f32 distance = sead::Mathf::sqrt(dir.x * dir.x + dir.z * dir.z);
        const auto front = mActor->getMtx().getBase(2);
        if (distance <= sead::Mathf::epsilon() && distance >= -sead::Mathf::epsilon())
            dir = front;

        sead::Vector3f axis;
        f32 angle;
        ksys::util::calcRotationAxisAndAngle(&axis, &angle, front, dir, sead::Vector3f::ey);
        if (angle > sead::Mathf::deg2rad(45.0f)) {
            const f32 limit = sead::Mathf::deg2rad(30.0f);
            sead::rotateY(&dir, sead::GlobalRandom::instance()->getF32Range(-limit, limit));
        } else {
            dir = front;
            sead::rotateY(&dir, (axis.y > 0.0f ? 1.0f : -1.0f) * random_turn());
        }
    } else {
        mActor->getMtx().getBase(dir, 2);
        const s32 side = s32(sead::GlobalRandom::instance()->getU32() & 2) - 1;
        sead::rotateY(&dir, side * random_turn());
        const auto start = mActor->getMtx().getTranslation();
        if (act::rayCastSimple(start, start + dir * 5.0f, nullptr, nullptr, nullptr, 0.5f))
            dir = -dir;
    }
    pack.addVec3(mActor->getMtx().getTranslation() + dir, "TargetPos", -1);
    changeChild("回転", &pack);
}

void BokoblinRoam::loadParams_() {
    getStaticParam(&mFreeIntervalMin_s, "FreeIntervalMin");
    getStaticParam(&mFreeIntervalMax_s, "FreeIntervalMax");
    getStaticParam(&mFreePer_s, "FreePer");
    getStaticParam(&mMoveIntervalMin_s, "MoveIntervalMin");
    getStaticParam(&mMoveIntervalMax_s, "MoveIntervalMax");
    getStaticParam(&mNoMoveTime_s, "NoMoveTime");
    getStaticParam(&mSpAttackServiceTime_s, "SpAttackServiceTime");
    getStaticParam(&mNoSpAttackMoveTime_s, "NoSpAttackMoveTime");
    getStaticParam(&mTerritory_s, "Territory");
    getStaticParam(&mTargetDistMin_s, "TargetDistMin");
    getStaticParam(&mTargetDistMax_s, "TargetDistMax");
    getStaticParam(&mSpAttackServiceDist_s, "SpAttackServiceDist");
    getStaticParam(&mSpAttackServiceAngle_s, "SpAttackServiceAngle");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getStaticParam(&mTurnCheckDist_s, "TurnCheckDist");
    getStaticParam(&mTurnCheckHeight_s, "TurnCheckHeight");
}

}  // namespace uking::ai
