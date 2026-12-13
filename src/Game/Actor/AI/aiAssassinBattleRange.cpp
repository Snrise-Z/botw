#include "Game/Actor/AI/aiAssassinBattleRange.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

AssassinBattleRange::AssassinBattleRange(const InitArg& arg) : EnemyBattle(arg) {}

AssassinBattleRange::~AssassinBattleRange() = default;

bool AssassinBattleRange::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void AssassinBattleRange::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    mScapeGoatTimer = static_cast<f32>(*mScapeGoatCheckInterval_s);
    mServiceTimer = static_cast<f32>(*mServiceCheckInterval_s);
}

void AssassinBattleRange::leave_() {
    EnemyBattle::leave_();
}

// NON_MATCHING: pure codegen difference (instruction scheduling). The target and actor position
// components used for the horizontal distance are loaded and subtracted in a different order.
void AssassinBattleRange::calc_() {
    auto* child = getCurrentChild();

    if (isCurrentChild("変わり身")) {
        child->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
        if (child->isFinished() || child->isFailed()) {
            mScapeGoatTimer = static_cast<f32>(*mScapeGoatCheckInterval_s);
            resetAttackIntervalTimer();
            changeToBattlePrepare();
        }
        return;
    }

    if (isCurrentChild("サービス")) {
        child->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
        if (child->isFinished() || child->isFailed()) {
            mServiceTimer = static_cast<f32>(*mServiceCheckInterval_s);
            changeToBattlePrepare();
        }
        return;
    }

    if (mScapeGoatTimer > 0.0f)
        ksys::Timer::update(&mScapeGoatTimer, -1.0f);
    if (mServiceTimer > 0.0f)
        ksys::Timer::update(&mServiceTimer, -1.0f);

    if (child->isChangeable() || child->isFinished() || child->isFailed()) {
        if (mScapeGoatTimer <= 0.0f && changeToSubstitutionChild()) {
            if (isCurrentChild("戦闘攻撃"))
                resetAttackIntervalTimer();
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("変わり身", &pack);
            return;
        }

        if (mServiceTimer <= 0.0f) {
            auto* actor = mActor;
            const sead::Vector3f target_pos = *getEnemyTargetPos(actor);
            const f32 dx = target_pos.x - actor->getMtx().m[0][3];
            const f32 dz = target_pos.z - actor->getMtx().m[2][3];
            if (dx * dx + dz * dz < (*mServiceDist_s) * (*mServiceDist_s)) {
                EnemyBattle::calc_();
                return;
            }

            const f32 chance = sead::GlobalRandom::instance()->getF32() * 100.0f;
            if (chance < static_cast<f32>(*mServicePer_s)) {
                if (isCurrentChild("戦闘攻撃"))
                    resetAttackIntervalTimer();
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
                changeChild("サービス", &pack);
                return;
            }

            mServiceTimer = static_cast<f32>(*mServiceCheckInterval_s);
        }
    }

    EnemyBattle::calc_();
}

bool AssassinBattleRange::changeToSubstitutionChild() {
    const f32 chance = sead::GlobalRandom::instance()->getF32() * 100.0f;
    if (chance < *mScapeGoatPer_s) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("変わり身", &pack);
        return true;
    }

    mScapeGoatTimer = static_cast<f32>(*mScapeGoatCheckInterval_s);
    return false;
}

bool AssassinBattleRange::isChangeable() const {
    return !isCurrentChild("戦闘攻撃") && !isCurrentChild("変わり身") &&
           getCurrentChild()->isChangeable();
}

void AssassinBattleRange::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mScapeGoatCheckInterval_s, "ScapeGoatCheckInterval");
    getStaticParam(&mServiceCheckInterval_s, "ServiceCheckInterval");
    getStaticParam(&mServicePer_s, "ServicePer");
    getStaticParam(&mScapeGoatPer_s, "ScapeGoatPer");
    getStaticParam(&mServiceDist_s, "ServiceDist");
}

}  // namespace uking::ai
