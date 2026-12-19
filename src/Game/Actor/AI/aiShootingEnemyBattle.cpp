#include "Game/Actor/AI/aiShootingEnemyBattle.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Camera/CameraMgr.h"

namespace uking::ai {

ShootingEnemyBattle::ShootingEnemyBattle(const InitArg& arg) : EnemyBattle(arg) {}

ShootingEnemyBattle::~ShootingEnemyBattle() = default;

bool ShootingEnemyBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void ShootingEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    mIsInCameraView = false;
    mOutScreenAttackCount = 0;
}

void ShootingEnemyBattle::leave_() {
    EnemyBattle::leave_();
}

void ShootingEnemyBattle::calc_() {
    if (!mIsInCameraView && !isOutOfCameraView())
        mIsInCameraView = true;

    if (isCurrentChild("画面外攻撃")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            if (child->isFailed()) {
                setFailed();
            } else {
                resetAttackIntervalTimer();
                changeToBattlePrepare();
            }
        } else {
            const bool in_camera = mIsInCameraView;
            const sead::Vector3f* target_center = getEnemyTargetCenterPos(mActor);
            if (in_camera) {
                child->setDynamicParam(*target_center, "TargetPos");
            } else {
                const sead::Vector3f pos = *target_center + mOutScreenAttackOffset;
                child->setDynamicParam(pos, "TargetPos");
            }
        }
    } else {
        EnemyBattle::calc_();
    }
}

void ShootingEnemyBattle::changeToBattleAttack() {
    if (!mIsInCameraView && mOutScreenAttackCount < *mOutScreenAttackNum_s) {
        changeToOffScreenAttackChild();
        return;
    }

    EnemyBattle::changeToBattleAttack();
}

void ShootingEnemyBattle::changeToOffScreenAttackChild() {
    calcRandomSideOutScreenAttackOffset(&mOutScreenAttackOffset);

    sead::Vector3f pos = *getEnemyTargetCenterPos(mActor);
    pos += mOutScreenAttackOffset;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("画面外攻撃", &pack);
    mOutScreenAttackCount++;
}

// NON_MATCHING: codegen only. The compiler orders the target position loads, the horizontal
// subtraction and the final multiplications differently, assigning the intermediate direction
// components to different registers; the computed direction, side vector and offset are identical.
void ShootingEnemyBattle::calcRandomSideOutScreenAttackOffset(sead::Vector3f* offset) {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = *getEnemyTargetCenterPos(mActor) - actor_pos;
    dir.normalize();

    // The side direction on the horizontal plane: perpendicular to the direction to the target.
    sead::Vector3f side = dir.cross(sead::Vector3f::ey);
    side.normalize();

    const f32 offset_dist = *mOutScrnAtkOffset_s;

    // Randomly pick one of the two sides.
    const s32 sign = static_cast<s32>(sead::GlobalRandom::instance()->getU32() & 2) - 1;
    sead::Vector3f result = side * static_cast<f32>(sign);
    result.x *= offset_dist;
    result.y = result.y * offset_dist + *mOutScrnAtkOffsetY_s;
    result.z *= offset_dist;
    *offset = result;
}

// NON_MATCHING: codegen only. The compiler groups the loads of the actor position and stores the
// first two components with a store-pair instruction instead of loading and storing each component
// one at a time; the values, the calls and the branches are identical.
bool ShootingEnemyBattle::isOutOfCameraView() {
    return !cam::isVisibleFromCameraWithinDistance(mActor->getMtx().getTranslation(), 0.1f,
                                                   *mOutScreenDist_s);
}

bool ShootingEnemyBattle::canAttack() {
    return isTargetInAttackAngle();
}

bool ShootingEnemyBattle::isTargetInAttackAngle() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    // The attack angle only counts once the enemy's global no-attack time is over.
    if (enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon())
        return uking::act::isPosInMtxFrontConeHorizontal(*getEnemyTargetPos(mActor),
                                                         mActor->getMtx(), *mAttackAngle_s);

    return false;
}

void ShootingEnemyBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mOutScreenAttackNum_s, "OutScreenAttackNum");
    getStaticParam(&mOutScreenDist_s, "OutScreenDist");
    getStaticParam(&mOutScrnAtkOffset_s, "OutScrnAtkOffset");
    getStaticParam(&mOutScrnAtkOffsetY_s, "OutScrnAtkOffsetY");
}

}  // namespace uking::ai
