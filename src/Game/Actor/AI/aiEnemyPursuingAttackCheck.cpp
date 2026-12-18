#include "Game/Actor/AI/aiEnemyPursuingAttackCheck.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

EnemyPursuingAttackCheck::EnemyPursuingAttackCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyPursuingAttackCheck::~EnemyPursuingAttackCheck() = default;

bool EnemyPursuingAttackCheck::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!isCurrentChild("通常戦闘"))
        return false;
    return getCurrentChild()->isFinished();
}

bool EnemyPursuingAttackCheck::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!isCurrentChild("通常戦闘"))
        return false;
    return getCurrentChild()->isFailed();
}

bool EnemyPursuingAttackCheck::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void EnemyPursuingAttackCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    mTimer.reset(0.0f);

    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::Guarding) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("通常戦闘", &pack);
        return;
    }

    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);

    if (isTargetFacingAwayInFrontCone()) {
        changeToPursuitAttack();
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("通常戦闘", &pack);
    }
}

void EnemyPursuingAttackCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyPursuingAttackCheck::loadParams_() {
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackIntervalRand_s, "PursuingAttackIntervalRand");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
    getStaticParam(&mAttackAng_s, "AttackAng");
}

// NON_MATCHING: register allocation and block layout only. The compiler keeps the normalised
// forward direction's horizontal components in floating-point registers instead of general-purpose
// ones, orders the early-out blocks differently, and uses the ordered form of the timer's
// floating-point comparison; the direction, the negated dot product and the control flow are
// otherwise identical.
bool EnemyPursuingAttackCheck::isTargetFacingAwayInFrontCone() {
    auto* actor = mActor;
    if (!actor)
        return false;

    const auto* enemy_level = actor->getParam()->getRes().mGParamList->getEnemyLevel();
    if (!enemy_level || !enemy_level->mIsBackSwiftAttack.ref())
        return false;

    if (mTimer.value > sead::Mathf::epsilon())
        return false;

    if (!uking::act::isEnemyInCombatStateMaybe(actor, false))
        return false;

    if (!uking::act::isPosInMtxFrontConeHorizontal(*getEnemyTargetPos(actor), actor->getMtx(),
                                                   *mAttackAng_s))
        return false;

    const sead::Matrix34f* target_mtx = getEnemyTargetMtx(actor);
    sead::Vector3f front_dir((*target_mtx)(0, 2), 0.0f, (*target_mtx)(2, 2));
    front_dir.normalize();

    sead::Vector3f dir = *getEnemyTargetPos(actor) - actor->getMtx().getTranslation();
    dir.y = 0.0f;
    dir.normalize();

    // The original negates the dot product by hand, so the comparison is written in terms of the
    // horizontal components only.
    return front_dir.y * dir.y - front_dir.x * dir.x - front_dir.z * dir.z <=
           sead::Mathf::cos(*mPursuingAttackStartAng_s);
}

void EnemyPursuingAttackCheck::changeToPursuitAttack() {
    const s32 rand = *mPursuingAttackIntervalRand_s;
    const s32 interval = *mPursuingAttackInterval_s;
    const s32 interval_min =
        static_cast<s32>(static_cast<f32>(rand) * -0.5f + static_cast<f32>(interval));
    mTimer.reset(static_cast<f32>(
        sead::GlobalRandom::instance()->getS32Range(interval_min, interval_min + rand)));

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("追撃ち攻撃", &pack);
}

void EnemyPursuingAttackCheck::calc_() {
    auto* child = getCurrentChild();
    const bool is_pursuit_attack_child =
        (child->isFinished() || child->isFailed()) && isCurrentChild("追撃ち攻撃");

    child = getCurrentChild();
    if (is_pursuit_attack_child) {
        if (child->isFailed()) {
            setFailed();
            return;
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("通常戦闘", &pack);
        return;
    }

    if (child->isChangeable() && isCurrentChild("通常戦闘") && isTargetFacingAwayInFrontCone()) {
        changeToPursuitAttack();
        return;
    }

    if (isCurrentChild("通常戦闘")) {
        if (!(mTimer.value <= sead::Mathf::epsilon()))
            mTimer.update();
    }

    getCurrentChild()->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
}

}  // namespace uking::ai
