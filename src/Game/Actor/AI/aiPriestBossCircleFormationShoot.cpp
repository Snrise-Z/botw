#include "Game/Actor/AI/aiPriestBossCircleFormationShoot.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

PriestBossCircleFormationShoot::PriestBossCircleFormationShoot(const InitArg& arg)
    : PriestBossFormation(arg) {}

PriestBossCircleFormationShoot::~PriestBossCircleFormationShoot() = default;

bool PriestBossCircleFormationShoot::init_(sead::Heap* heap) {
    return PriestBossFormation::init_(heap);
}

void PriestBossCircleFormationShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossFormation::enter_(params);
    changeToWait();
}

void PriestBossCircleFormationShoot::calc_() {
    PriestBossFormation::calc_();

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
            body->setLinearVelocity(sead::Vector3f::zero);
            body->setAngularVelocity(sead::Vector3f::zero);
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("陣形作成後待機", &pack);
    }
}

void PriestBossCircleFormationShoot::leave_() {
    PriestBossFormation::leave_();
}

void PriestBossCircleFormationShoot::loadParams_() {
    PriestBossFormation::loadParams_();
    getStaticParam(&mHomingAttackTime_s, "HomingAttackTime");
}

// NON_MATCHING: codegen only. The stack slot for the weapon action request and the temporary
// parameter-name strings is laid out before the parameter pack instead of after it, which changes
// register allocation and which callee-saved registers are used, and the two timer writes are not
// paired. The calls, conditions and stored values are identical.
void PriestBossCircleFormationShoot::changeToAttack() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetCenterPos(mActor), "TargetPos", -1);

    if (auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
            *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a))) {
        if (auto* root_ai = mActor->getRootAi())
            root_ai->getMapUnitParams().setString(unit->mArrowName, "ArrowName");
    }

    {
        uking::act::Weapon::ActionRequest request;
        request.action = 2;
        uking::ai::requestEquippedWeaponAction(mActor, 0, request);
    }

    changeChild("攻撃", &pack);

    mTimer.reset(*mHomingAttackTime_s * ksys::VFR::instance()->getFrameRate(), -1.0f);
}

void PriestBossCircleFormationShoot::changeToWait() {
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

bool PriestBossCircleFormationShoot::checkFormationStepFinished() {
    if (isCurrentChild("陣形作成後待機"))
        return false;

    return PriestBossFormation::checkFormationStepFinished();
}

}  // namespace uking::ai
