#include "Game/Actor/AI/aiLynelOnNoNavMeshPos.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

LynelOnNoNavMeshPos::LynelOnNoNavMeshPos(const InitArg& arg)
    : Ai(arg), mJumpTimer(mActor, 0.0f, 0.0f) {}

LynelOnNoNavMeshPos::~LynelOnNoNavMeshPos() = default;

bool LynelOnNoNavMeshPos::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline f32 LynelOnNoNavMeshPos::getTargetDistanceXZ() const {
    const auto pos = mActor->getMtx().getTranslation();
    const auto& target = *getEnemyTargetPos(mActor);
    return sead::Vector2f(pos.x - target.x, pos.z - target.z).length();
}

inline bool LynelOnNoNavMeshPos::isOnSteepSlope() const {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return false;
    const f32 threshold = sead::Mathf::cos(*mHeavySlopeAngle_s);
    sead::Vector3f normal;
    return (cc->getGroundNormalMaybe(&normal) && normal.y < threshold) ||
           mActor->getMtx().getBase(1).y < threshold;
}

inline bool LynelOnNoNavMeshPos::canJumpToTarget(f32 distance) const {
    if (*mHyperJumpDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s) < distance)
        return false;
    const s32 state = getEnemyTargetStateMaybe(mActor);
    if (state != 5 && state != 2)
        return false;
    auto* nav = mActor->getNavMeshCharacter();
    sead::Vector3f pos;
    return nav && nav->queryNearestPosition(&pos, *getEnemyTargetPos(mActor), 2.0f).isValid();
}

inline void LynelOnNoNavMeshPos::changeToTargetChild(const char* name) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild(name, &pack);
}

void LynelOnNoNavMeshPos::enter_(ksys::act::ai::InlineParamPack* params) {
    mJumpTimer.reset(static_cast<f32>(*mJumpTimer_s));
    const f32 distance = getTargetDistanceXZ();
    if (!isOnSteepSlope() ||
        *mNoJumpDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s) >= distance) {
        changeToTargetChild("戦闘");
    } else if (canJumpToTarget(distance)) {
        changeToTargetChild("ジャンプ");
    } else {
        changeToTargetChild("超ジャンプ");
    }
}

// NON_MATCHING: The child vtable is reloaded separately on the failed and changeable paths
// instead of sharing a load before the branch. The child queries are unchanged.
void LynelOnNoNavMeshPos::calc_() {
    mJumpTimer.update();
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
        } else if (!isCurrentChild("戦闘")) {
            setFinished();
        } else if (canJumpToTarget(getTargetDistanceXZ())) {
            changeToTargetChild("ジャンプ");
        } else if (isOnSteepSlope()) {
            changeToTargetChild("超ジャンプ");
        } else {
            changeToTargetChild("ジャンプ");
        }
        return;
    }

    if (child->isChangeable() && isCurrentChild("戦闘")) {
        const f32 time = mJumpTimer.getValue();
        const f32 distance = getTargetDistanceXZ();
        const bool steep = isOnSteepSlope();
        if (time <= sead::Mathf::epsilon() ||
            !(*mNoJumpDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s) >= distance) ||
            steep) {
            if (canJumpToTarget(distance))
                changeToTargetChild("ジャンプ");
            else if (steep)
                changeToTargetChild("超ジャンプ");
        }
    }
    getCurrentChild()->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
}

void LynelOnNoNavMeshPos::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelOnNoNavMeshPos::loadParams_() {
    getStaticParam(&mJumpTimer_s, "JumpTimer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mHeavySlopeAngle_s, "HeavySlopeAngle");
    getStaticParam(&mNoJumpDist_s, "NoJumpDist");
    getStaticParam(&mHyperJumpDist_s, "HyperJumpDist");
}

}  // namespace uking::ai
