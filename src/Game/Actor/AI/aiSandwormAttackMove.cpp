#include "Game/Actor/AI/aiSandwormAttackMove.h"

#include <gsys/gsysModel.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SandwormAttackMove::SandwormAttackMove(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mDamageCallback(getActor()->getModel()) {}

SandwormAttackMove::~SandwormAttackMove() = default;

SandwormAttackMove::DamageCallback::~DamageCallback() = default;

bool SandwormAttackMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SandwormAttackMove::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::SafeString& damage_base_node = mDamageBaseNode_s;
    mDamageCallback.mBoneAccessKey.search(mDamageCallback.mModel, damage_base_node);
    mDamageCallback.mDamageAngle = *mDamageAngle_s;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("攻撃移動", &pack);
}

void SandwormAttackMove::leave_() {
    removeDamageCallbackTiming(mActor, &mDamageCallback);
}

void SandwormAttackMove::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("攻撃移動")) {
            removeDamageCallbackTiming(mActor, &mDamageCallback);
            if (uking::act::isNavAgentOnTraversableFace(mActor))
                changeToLeaveChild();
            else
                setFinished();
            return;
        }
        setFinished();
    } else if (child->isChangeable()) {
        if (isCurrentChild("離脱")) {
            sead::Vector3f diff = mActor->getMtx().getTranslation() - *mTargetPos_d;
            const f32 dist = sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);
            if (dist > *mSecessionDist_s || !uking::act::isNavAgentOnTraversableFace(mActor))
                setFinished();
        } else if (isCurrentChild("攻撃移動")) {
            sead::Vector3f diff = mActor->getMtx().getTranslation() - *mTargetPos_d;
            const f32 dist = sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);
            if (dist > *mLostDist_s)
                setFailed();
        }
    }

    if (isCurrentChild("攻撃移動"))
        child->setDynamicParam(*mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the compiler schedules the base vector temporary differently. The original
// materialises it on the stack before the multiply/add while this build keeps it in registers;
// the control flow and result are identical.
void SandwormAttackMove::changeToLeaveChild() {
    sead::Vector3f pos;
    pos.setScaleAdd(*mSecessionDist_s, mActor->getMtx().getBase(2),
                    mActor->getMtx().getTranslation());

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("離脱", &pack);
}

void SandwormAttackMove::loadParams_() {
    getStaticParam(&mSecessionDist_s, "SecessionDist");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mDamageAngle_s, "DamageAngle");
    getStaticParam(&mLostDist_s, "LostDist");
    getStaticParam(&mDamageBaseNode_s, "DamageBaseNode");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
