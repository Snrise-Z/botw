#include "Game/Actor/AI/aiWaistRotEnemyArrowAttack.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WaistRotEnemyArrowAttack::WaistRotEnemyArrowAttack(const InitArg& arg)
    : EnemyBaseArrowAttack(arg) {}

WaistRotEnemyArrowAttack::~WaistRotEnemyArrowAttack() = default;

bool WaistRotEnemyArrowAttack::init_(sead::Heap* heap) {
    return EnemyBaseArrowAttack::init_(heap);
}

void WaistRotEnemyArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mPredictTime = 0.0f;
    mTargetVelocity = sead::Vector3f::zero;
    EnemyBaseArrowAttack::enter_(params);
}

void WaistRotEnemyArrowAttack::leave_() {
    EnemyBaseArrowAttack::leave_();
}

void WaistRotEnemyArrowAttack::calc_() {
    EnemyBaseArrowAttack::calc_();
}

void WaistRotEnemyArrowAttack::updateExtraMaybe() {}

void WaistRotEnemyArrowAttack::changeToAttackChild() {
    if (*mRandomPredictFrame_s > 0) {
        mPredictTime = *mRandomPredictFrame_s * sead::GlobalRandom::instance()->getF32();
        mTargetVelocity = *getEnemyTargetVelocity(mActor);
    }

    EnemyBaseArrowAttack::changeToAttackChild();
}

// NON_MATCHING: pure codegen difference. The commutative floating-point additions use the opposite
// operand order and the live values are assigned to different registers; the computed vector is
// identical.
void WaistRotEnemyArrowAttack::updateChildTargetPos() {
    if (!isCurrentChild("攻撃")) {
        EnemyBaseArrowAttack::updateChildTargetPos();
        return;
    }

    if (mPredictTime <= 0.0f) {
        getCurrentChild()->setDynamicParam(*getEnemyTargetCenterPos(mActor), "TargetPos");
        return;
    }

    mTargetVelocity *= 0.9f;

    const sead::Vector3f* velocity = getEnemyTargetVelocity(mActor);
    mTargetVelocity.x += velocity->x * 0.1f;
    mTargetVelocity.y += velocity->y * 0.1f;
    mTargetVelocity.z += velocity->z * 0.1f;

    const sead::Vector3f* base = getEnemyTargetCenterPos(mActor);
    sead::Vector3f target_pos;
    target_pos.x = base->x + mTargetVelocity.x * mPredictTime;
    target_pos.y = base->y + mTargetVelocity.y * mPredictTime;
    target_pos.z = base->z + mTargetVelocity.z * mPredictTime;
    getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
}

void WaistRotEnemyArrowAttack::loadParams_() {
    EnemyBaseArrowAttack::loadParams_();
    getStaticParam(&mRandomPredictFrame_s, "RandomPredictFrame");
}

}  // namespace uking::ai
