#include "Game/Actor/AI/aiPriestBossWalkAttack.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {

f32 getTurnAngle(const sead::Vector3f& forward, const sead::Vector3f& pos,
                 const sead::Vector3f& target) {
    sead::Vector3f dir(target.x - pos.x, 0.0f, target.z - pos.z);
    dir.normalize();
    if (dir.isNan() || dir == sead::Vector3f(0.0f, 0.0f, 0.0f))
        dir = forward;
    return sead::Mathf::acos(sead::Mathf::clamp(forward.dot(dir), -1.0f, 1.0f));
}

void updatePlayerDistance(const ksys::act::ai::Ai& ai) {
    const auto pos = ai.getActor()->getMtx().getTranslation();
    const auto& player = uking::act::getPlayerPosition();
    const sead::Vector2f delta(pos.x - player.x, pos.z - player.z);
    const f32 distance = delta.length();
    ai.getActor()->getASList()->setObjectValue(0x10, 0, distance);
}

}  // namespace

PriestBossWalkAttack::PriestBossWalkAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PriestBossWalkAttack::~PriestBossWalkAttack() = default;

bool PriestBossWalkAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: Forward-vector saves and the NaN and zero tests differ. Only the unscaled
// path skips the Y NaN test. The dot additions swap operands without regrouping, which can
// affect NaN payloads, and the upper clamp uses the opposite branch.
void PriestBossWalkAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* nav = mActor->getNavMeshCharacter();
    if (!nav) {
        setFailed();
        return;
    }

    nav->resetSearchResult();
    nav->setGoalPos(*mTargetPos_d);
    nav->setGoalDistanceTolerance(*mGoalDistanceTolerance_s);

    const auto& mtx = mActor->getMtx();
    const auto angle = getTurnAngle(mtx.getBase(2), mtx.getTranslation(), *mTargetPos_d);
    if (angle > *mAngleNeedTurn_s)
        changeChildWithTargetPos("回転");
    else
        changeChildWithTargetPos("待機");
    mTriedMoveFromWait = false;
}

// NON_MATCHING: Same turn differences as enter_. Neither navigation path spills its state
// sample after unlocking. Stack slot reuse and the order of attack parameter loads also differ.
void PriestBossWalkAttack::calc_() {
    auto* child = getCurrentChild();
    auto* nav = mActor->getNavMeshCharacter();
    if (!child || !nav)
        return;

    child->setDynamicParam(*mTargetPos_d, "TargetPos");
    if (isCurrentChild("待機")) {
        if (!mTriedMoveFromWait) {
            switch (nav->getState()) {
            case 1:
                changeToMoveChild();
                mTriedMoveFromWait = true;
                break;
            case 2:
            case 3:
                setFinished();
                break;
            }
        }
    } else if (isCurrentChild("移動")) {
        nav->setGoalPos(*mTargetPos_d);
        if (auto* list = mActor->getASList()) {
            if (list->invokeSequenceCallback(0x2e, nullptr, 0, 0,
                                             &ksys::as::getASEventForFourthSlot, 0, true)) {
                updatePlayerDistance(*this);
            }
        }

        switch (nav->getState()) {
        case 0:
        case 1: {
            const auto& mtx = mActor->getMtx();
            const auto angle = getTurnAngle(mtx.getBase(2), mtx.getTranslation(), *mTargetPos_d);
            if (angle > *mAngleNeedTurn_s)
                changeChildWithTargetPos("回転");
            break;
        }
        case 2:
        case 3:
            setFinished();
            changeChildWithTargetPos("待機");
            break;
        }
    }

    // Test the child from the start of the frame, but dispatch using the current child name.
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("回転")) {
            changeToMoveChild();
        } else if (isCurrentChild("移動")) {
            setFinished();
            changeChildWithTargetPos("待機");
        }
    }

    ksys::as::ASEvent event;
    if (auto* list = mActor->getASList()) {
        if (list->invokeSequenceCallback(3, &event, 0, 0, &ksys::as::getASEventForSecondSlot, 0,
                                         true)) {
            const sead::SafeString name = event.mName;
            uking::act::addAtkBodyToWorldByName(mActor, name, &mActor->getMtx());
            auto* sensor = uking::act::getActorAttackSensor(mActor);
            sensor->setAttackParams(*mAtPowerReduce_s, *mAtType_s, *mAtAttr_s, *mAtDamage_s,
                                    *mAtPower_s, *mAtImpact_s, *mAtShieldBreakPower_s,
                                    *mAtDirType_s, false, 1, -1);
        }
    }
    if (auto* list = mActor->getASList()) {
        if (list->invokeSequenceCallback(3, &event, 0, 0, &ksys::as::getASEventForThirdSlot, 0,
                                         true)) {
            const sead::SafeString name = event.mName;
            uking::act::removeAtkBodyFromWorldByName(mActor, name);
        }
    }
}

void PriestBossWalkAttack::changeToMoveChild() {
    updatePlayerDistance(*this);
    changeChildWithTargetPos("移動");
}

void PriestBossWalkAttack::leave_() {
    uking::act::removeAtkRigidBodiesFromWorld(mActor);
}

void PriestBossWalkAttack::loadParams_() {
    getStaticParam(&mAtDirType_s, "AtDirType");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtType_s, "AtType");
    getStaticParam(&mAtShieldBreakPower_s, "AtShieldBreakPower");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mAtPowerReduce_s, "AtPowerReduce");
    getStaticParam(&mAtPower_s, "AtPower");
    getStaticParam(&mAtDamage_s, "AtDamage");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mAngleNeedTurn_s, "AngleNeedTurn");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

}  // namespace uking::ai
