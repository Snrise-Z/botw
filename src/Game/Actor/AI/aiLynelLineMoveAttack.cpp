#include "Game/Actor/AI/aiLynelLineMoveAttack.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LynelLineMoveAttack::LynelLineMoveAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelLineMoveAttack::~LynelLineMoveAttack() = default;

bool LynelLineMoveAttack::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool LynelLineMoveAttack::isFinished() const {
    if (isCurrentChild("攻撃"))
        return getCurrentChild()->isFinished();
    return false;
}

bool LynelLineMoveAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelLineMoveAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    if (*mIsSkipPrepare_d) {
        const f32 radius =
            *mGoalRadius_s + uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s);
        if (uking::act::checkNavMeshLineOfSightToTarget(getActor(), mTargetPos_d, nullptr, -1,
                                                        radius)) {
            changeToAttack();
            return;
        }
    }

    changeToPrepareChild();
}

void LynelLineMoveAttack::changeToAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mTargetVel_d, "TargetVel", -1);
    changeChild("攻撃", &params);
}

void LynelLineMoveAttack::changeToPrepareChild() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mTargetVel_d, "TargetVel", -1);
    changeChild("準備", &params);
}

void LynelLineMoveAttack::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("準備") && child->isFinished()) {
            const f32 radius =
                *mGoalRadius_s + uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s);
            if (uking::act::checkNavMeshLineOfSightToTarget(getActor(), mTargetPos_d, nullptr, -1,
                                                            radius))
                changeToAttack();
            else
                setFailed();
            return;
        }
    } else {
        // Ask the child whether it may be changed; some AI overrides update their state here.
        child->isChangeable();
    }

    auto* current = getCurrentChild();
    current->setDynamicParam(*mTargetPos_d, "TargetPos");
    current->setDynamicParam(*mTargetVel_d, "TargetVel");
}

void LynelLineMoveAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelLineMoveAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mGoalRadius_s, "GoalRadius");
    getDynamicParam(&mIsSkipPrepare_d, "IsSkipPrepare");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

}  // namespace uking::ai
