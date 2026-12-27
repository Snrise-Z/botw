#include "Game/Actor/AI/aiEnemyRangeKeepSwimMove.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

EnemyRangeKeepSwimMove::EnemyRangeKeepSwimMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyRangeKeepSwimMove::~EnemyRangeKeepSwimMove() = default;

bool EnemyRangeKeepSwimMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline f32 EnemyRangeKeepSwimMove::getTargetDistance() const {
    const auto& target = *getEnemyTargetPos(mActor);
    const auto pos = mActor->getMtx().getTranslation();
    auto delta = target;
    delta -= pos;
    delta.y = 0.0f;
    return delta.length();
}

inline bool EnemyRangeKeepSwimMove::isTooFar() const {
    return getTargetDistance() >
           *mBaseDist_s + *mFarDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

inline bool EnemyRangeKeepSwimMove::shouldBackAway() {
    return getTargetDistance() <
               *mBaseDist_s + *mCloseDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s) &&
           !isAwayPosBlockedOrOnValidNavFace();
}

inline void EnemyRangeKeepSwimMove::changeToTargetMove(const char* child) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild(child, &pack);
}

void EnemyRangeKeepSwimMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mOutDistTimer.reset(sead::GlobalRandom::instance()->getS32Range(8, 20));
    if (isTooFar())
        changeToTargetMove("戦闘歩行");
    else if (shouldBackAway())
        changeToTargetMove("戦闘後ずさり");
    else if (const s8 direction = chooseSwimMoveDirection())
        changeToSideMove(direction);
    else
        changeToTargetMove("戦闘待機");
    mTimer.reset(f32(*mTime_s));
}

bool EnemyRangeKeepSwimMove::isAwayPosBlockedOrOnValidNavFace() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    auto away = pos - *getEnemyTargetPos(mActor);
    away.y = 0.0f;
    away.normalize();
    auto target = pos;
    target += away * 5.0f;
    if (!act::checkNavMeshLineOfSightFromActorToTarget(mActor, &target, nullptr, 3.0f))
        return true;

    auto face = ksys::phys::HavokAI::instance()->queryNavMeshLineOfSight(nullptr, target, 3.0f);
    if (face.isValid() && ksys::phys::getNavMeshFaceType(&face) != 6)
        return true;
    return false;
}

namespace {

sead::Vector3f getFrameGravity(ksys::act::Actor* actor) {
    sead::Vector3f gravity;
    act::getActorGravity(&gravity, actor);
    return gravity * (1.0f / 900.0f);
}

sead::Vector3f getUpDir(const sead::Vector3f& gravity) {
    auto up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

// NON_MATCHING: Gravity and up use different registers; the signed balance conversion is later.
s8 EnemyRangeKeepSwimMove::chooseSwimMoveDirection() {
    const auto gravity = getFrameGravity(mActor);
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    auto to_target = *getEnemyTargetPos(mActor);
    to_target -= pos;
    to_target.normalize();

    // Weight each side by the distances of nearby enemies, truncating after each addition.
    const auto& pool = mActor->getAwareness()->getSourcePool();
    s8 balance = 0;
    for (int i = 0; i < 5; ++i) {
        if (pool.getNumSources() <= i)
            break;
        auto* source = pool.getSource(i);
        if (!source)
            break;
        if (!ksys::act::isEnemyProfile(&source->getTargetLink()))
            continue;
        if (source->getDistance() > *mSpaceDist_s)
            break;

        auto offset = source->getMtx().getTranslation();
        offset -= pos;
        ksys::util::projectOnPlane(&offset, offset, getUpDir(gravity));
        const f32 side = to_target.x * offset.z - to_target.z * offset.x;
        const f32 signed_distance = side > 0.0f ? source->getDistance() : -source->getDistance();
        const s32 next_balance = s32(balance + signed_distance);
        balance = s8(next_balance);
    }
    if (balance == 0)
        return 0;

    const s8 direction = balance > 0 ? -1 : 1;
    auto target = *getEnemyTargetPos(mActor);
    target -= pos;
    target = {-target.z, 0.0f, target.x};
    target.normalize();
    target *= direction;
    target *= *mSpaceDist_s;
    target += pos;
    if (*mIsCheckCliff_s &&
        act::checkNavMeshLineOfSightAlongDir(2.0f, mActor, target, nullptr, 1, nullptr))
        return 0;
    if (act::raycastEntityGroundWithYOffset(pos, target, 0, nullptr, nullptr, nullptr, 0.1f))
        return 0;
    return direction;
}

void EnemyRangeKeepSwimMove::changeToSideMove(s8 direction) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    pack.addInt(direction, "RotDir", -1);
    changeChild("横移動", &pack);
}

void EnemyRangeKeepSwimMove::calc_() {
    mTimer.update();
    updateOutDistTimer();
    if (mOutDistTimer.value <= sead::Mathf::epsilon()) {
        setFailed();
        return;
    }

    getCurrentChild()->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘歩行")) {
            if (getCurrentChild()->isFailed()) {
                setFailed();
                return;
            }
            updateCloseDistTimer();
            if (mCloseDistTimer.value <= sead::Mathf::epsilon())
                changeToTargetMove("戦闘後ずさり");
            else if (const s8 direction = chooseSwimMoveDirection())
                changeToSideMove(direction);
            else
                changeToTargetMove("戦闘待機");
        } else if (isCurrentChild("戦闘後ずさり")) {
            if (isTooFar())
                changeToTargetMove("戦闘歩行");
            else
                changeToTargetMove("戦闘待機");
        } else {
            changeToTargetMove("戦闘待機");
        }
        return;
    }

    if (isCurrentChild("戦闘待機")) {
        updateCloseDistTimer();
    } else if (isCurrentChild("戦闘歩行")) {
        updateOutDistTimer();
        updateCloseDistTimer();
    } else if (isCurrentChild("横移動")) {
        getCurrentChild()->setDynamicParam(chooseSwimMoveDirection(), "RotDir");
    }
    if (!getCurrentChild()->isChangeable())
        return;

    if (*mTime_s >= 0 && mTimer.value <= sead::Mathf::epsilon())
        setFinished();
    if (isCurrentChild("戦闘待機")) {
        if (isTooFar())
            changeToTargetMove("戦闘歩行");
        else if (mCloseDistTimer.value <= sead::Mathf::epsilon())
            changeToTargetMove("戦闘後ずさり");
        else if (const s8 direction = chooseSwimMoveDirection())
            changeToSideMove(direction);
    } else if (isCurrentChild("戦闘歩行")) {
        if (mOutDistTimer.value <= sead::Mathf::epsilon())
            setFailed();
    } else if (isCurrentChild("横移動")) {
        if (chooseSwimMoveDirection() == 0)
            changeToTargetMove("戦闘待機");
    }
}

void EnemyRangeKeepSwimMove::updateOutDistTimer() {
    if (getTargetDistance() >
        *mBaseDist_s + *mOutDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s)) {
        if (!(mOutDistTimer.value <= sead::Mathf::epsilon()))
            mOutDistTimer.update();
    } else {
        mOutDistTimer.reset(sead::GlobalRandom::instance()->getS32Range(4, 11));
    }
}

// NON_MATCHING: The close timer address is computed separately instead of while loading its value.
void EnemyRangeKeepSwimMove::updateCloseDistTimer() {
    if (shouldBackAway()) {
        if (!(mCloseDistTimer.value <= sead::Mathf::epsilon()))
            mCloseDistTimer.update();
    } else {
        mCloseDistTimer.reset(sead::GlobalRandom::instance()->getS32Range(15, 30));
    }
}

void EnemyRangeKeepSwimMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyRangeKeepSwimMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getStaticParam(&mIsCheckCliff_s, "IsCheckCliff");
}

}  // namespace uking::ai
