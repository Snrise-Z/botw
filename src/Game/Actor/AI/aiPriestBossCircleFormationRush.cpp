#include "Game/Actor/AI/aiPriestBossCircleFormationRush.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

PriestBossCircleFormationRush::PriestBossCircleFormationRush(const InitArg& arg)
    : PriestBossFormation(arg) {}

PriestBossCircleFormationRush::~PriestBossCircleFormationRush() = default;

bool PriestBossCircleFormationRush::init_(sead::Heap* heap) {
    return PriestBossFormation::init_(heap);
}

void PriestBossCircleFormationRush::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossFormation::enter_(params);
    if (auto* cc = mActor->getCharacterController())
        cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
    changeToWait();
}

void PriestBossCircleFormationRush::leave_() {
    PriestBossFormation::leave_();
    if (auto* cc = mActor->getCharacterController())
        cc->setContactNone();
}

void PriestBossCircleFormationRush::calc_() {
    PriestBossFormation::calc_();
    if (auto* cc = mActor->getCharacterController())
        cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);

    auto* child = getCurrentChild();
    if (!child)
        return;

    if (isCurrentChild("攻撃")) {
        if (*mHomingAttackTime_s >= 0.0f) {
            if (mTimer.value <= sead::Mathf::epsilon())
                return;
            mTimer.update();
        }
        child->setDynamicParam(*getEnemyTargetCenterPos(mActor), "TargetPos");
    } else if (isCurrentChild("陣形作成後待機")) {
        auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
            *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));
        sead::Vector3f pos = sead::Vector3f::zero;
        if (!unit)
            return;

        const s32 index = unit->findEntryIndexByActor(mActor);
        if (!unit->getFormationPosMaybe(&pos, index))
            return;

        child->setDynamicParam(pos, "TargetPos");

        if (!child->isFinished() && !child->isFailed())
            return;

        if (auto* body = mActor->getPhysicsMainBody()) {
            body->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
            body->setAngularVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("陣形作成後待機", &pack);
    }
}

void PriestBossCircleFormationRush::changeToWait() {
    if (isCurrentChild("陣形作成_現れる")) {
        if (auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
                *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a))) {
            ksys::act::ai::InlineParamPack pack;
            sead::Vector3f pos = sead::Vector3f::zero;
            const s32 index = unit->findEntryIndexByActor(mActor);
            unit->getFormationPosMaybe(&pos, index);
            pack.addVec3(pos, "TargetPos", -1);
            changeChild("陣形作成後待機", &pack);
            return;
        }
    }
    changeChild("待機", nullptr);
}

void PriestBossCircleFormationRush::changeToAttack() {
    PriestBossFormation::changeToAttack();
    mTimer.reset(*mHomingAttackTime_s * static_cast<f32>(ksys::VFR::instance()->getFrameRate()));
}

bool PriestBossCircleFormationRush::checkFormationStepFinished() {
    if (isCurrentChild("陣形作成後待機"))
        return false;
    return PriestBossFormation::checkFormationStepFinished();
}

void PriestBossCircleFormationRush::loadParams_() {
    PriestBossFormation::loadParams_();
    getStaticParam(&mHomingAttackTime_s, "HomingAttackTime");
}

}  // namespace uking::ai
