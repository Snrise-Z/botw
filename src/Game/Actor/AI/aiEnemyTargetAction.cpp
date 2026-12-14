#include "Game/Actor/AI/aiEnemyTargetAction.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyTargetAction::EnemyTargetAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyTargetAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyTargetAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isTargetWithinAttackReach()) {
        if (isTargetWithinFrontAngle()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            addChildActionParams(&pack);
            changeChild("アクション", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("回転", &pack);
        }
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("移動", &pack);
    }
}

void EnemyTargetAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool EnemyTargetAction::isTargetWithinFrontAngle() {
    const sead::Vector3f target_pos = *mTargetPos_d;
    sead::Vector3f dir = target_pos - getActor()->getMtx().getTranslation();
    dir.normalize();
    return dir.dot(getActor()->getMtx().getBase(2)) >= sead::Mathf::cos(*mActionDir_s);
}

bool EnemyTargetAction::isTargetWithinAttackReach() {
    const sead::Vector3f target_pos = *mTargetPos_d;
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    const f32 distance = (target_pos - actor_pos).length();
    return distance < *mActionDist_s + uking::act::getWeaponAttackRange(getActor(), *mWeaponIdx_s);
}

void EnemyTargetAction::addChildActionParams(ksys::act::ai::InlineParamPack* params) {}

void EnemyTargetAction::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("アクション")) {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
        } else if (isCurrentChild("回転")) {
            if (isTargetWithinAttackReach()) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                addChildActionParams(&pack);
                changeChild("アクション", &pack);
            } else {
                setFailed();
            }
        } else if (isTargetWithinFrontAngle()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            addChildActionParams(&pack);
            changeChild("アクション", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("回転", &pack);
        }
        return;
    }

    if (child->isChangeable() && !isCurrentChild("アクション") && isTargetWithinAttackReach()) {
        if (isTargetWithinFrontAngle()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            addChildActionParams(&pack);
            changeChild("アクション", &pack);
            return;
        }

        if (!isCurrentChild("回転")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("回転", &pack);
            return;
        }
    }

    child->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void EnemyTargetAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mActionDist_s, "ActionDist");
    getStaticParam(&mActionDir_s, "ActionDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
