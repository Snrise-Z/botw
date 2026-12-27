#include "Game/Actor/AI/aiSwarmBattle.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Physics/System/physRayCast.h"

namespace uking::act {

/// Casts between two positions raised by the same offset, using the actor's system group.
bool raycastEntityGroundObjectRopeWithYOffsetActorGroup(
    const sead::Vector3f& from, const sead::Vector3f& to, f32 y_offset,
    ksys::phys::RayCast::NormalCheckingMode mode, ksys::act::Actor* actor, sead::Vector3f* hit_pos,
    sead::Vector3f* hit_normal, ksys::phys::MaterialMask* material);

}  // namespace uking::act

namespace uking::ai {

SwarmBattle::SwarmBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwarmBattle::~SwarmBattle() = default;

bool SwarmBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline void SwarmBattle::resetAttackInterval() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        enemy->mGlobalNoAtkTimer.reset(
            act::getRandomAttackInterval(*mAttackIntervalIntensity_s, &enemy->mAttackInterval));
    }
}

inline void SwarmBattle::changeToBattleChild(const char* name) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild(name, &pack);
}

void SwarmBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
    mConsecutiveAttackFailures = 0;
    resetAttackInterval();
    changeToBattleChild("戦闘準備");
}

void SwarmBattle::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘準備")) {
            if (child->isFinished())
                changeToBattleChild("戦闘攻撃");
            else
                setFailed();
        } else if (isCurrentChild("戦闘攻撃")) {
            resetAttackInterval();
            if (child->isFinished()) {
                mConsecutiveAttackFailures = 0;
                changeToBattleChild("戦闘準備");
            } else {
                ++mConsecutiveAttackFailures;
                changeToRapidAscendChild();
            }
        } else if (isCurrentChild("急上昇")) {
            if (child->isFinished())
                changeToBattleChild("戦闘準備");
            else
                changeToAscendFailedChild();
        } else if (isCurrentChild("上昇失敗")) {
            changeToBattleChild("戦闘準備");
        }
        return;
    }

    if (!child->isChangeable())
        return;
    if (isCurrentChild("戦闘攻撃") || isCurrentChild("戦闘準備"))
        child->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");

    if (mConsecutiveAttackFailures > 10) {
        setFailed();
        return;
    }
    if (isCurrentChild("戦闘準備") && canStartAttackOnTarget())
        changeToBattleChild("戦闘攻撃");
}

void SwarmBattle::changeToRapidAscendChild() {
    const auto& mtx = mActor->getMtx();
    sead::Vector3f dir;
    mtx.getBase(dir, 2);
    dir.y = 0.0f;
    const f32 length = dir.length();
    if (length > 0.0f)
        dir *= 0.1f / length;
    auto target = mtx.getTranslation();
    target += dir;
    target.y += *mFailedRiseHeight_s;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("急上昇", &pack);
}

// NON_MATCHING: The move distance is loaded later, between components of the translation.
// This changes temporary registers and operand order in the final vector addition.
void SwarmBattle::changeToAscendFailedChild() {
    const auto& mtx = mActor->getMtx();
    sead::Vector3f dir;
    mtx.getBase(dir, 2);
    dir.y = 0.0f;
    dir.normalize();
    dir *= *mRiseFailedMoveDist_s;
    auto target = mtx.getTranslation();
    target += dir;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("上昇失敗", &pack);
}

bool SwarmBattle::canStartAttackOnTarget() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->mGlobalNoAtkTimer.value <= sead::Mathf::epsilon()))
        return false;

    if (isEnemyTargetPlayer(mActor)) {
        using LodLevel = ksys::act::LodState::LodLevel;
        const auto level = mActor->getLodState()->getLodLevel();
        if (level == LodLevel::Near || level == LodLevel::Front) {
            if (!visibilityCheckMaybe(mActor->getMtx().getTranslation(), 3.0f))
                return false;
        } else {
            return false;
        }
    }

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    return !act::raycastEntityGroundObjectRopeWithYOffsetActorGroup(
        pos, *getEnemyTargetCenterPos(mActor), 0.0f,
        ksys::phys::RayCast::NormalCheckingMode::FrontFace, mActor, nullptr, nullptr, nullptr);
}

void SwarmBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwarmBattle::loadParams_() {
    getStaticParam(&mFailedRiseHeight_s, "FailedRiseHeight");
    getStaticParam(&mRiseFailedMoveDist_s, "RiseFailedMoveDist");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
}

bool SwarmBattle::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return isCurrentChild("戦闘準備") && getCurrentChild()->isFailed();
}

}  // namespace uking::ai
