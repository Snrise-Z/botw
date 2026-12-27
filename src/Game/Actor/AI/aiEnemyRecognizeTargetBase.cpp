#include "Game/Actor/AI/aiEnemyRecognizeTargetBase.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

EnemyRecognizeTargetBase::EnemyRecognizeTargetBase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyRecognizeTargetBase::~EnemyRecognizeTargetBase() = default;

bool EnemyRecognizeTargetBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyRecognizeTargetBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

bool EnemyRecognizeTargetBase::shouldBlowHorn() const {
    if (*mSpreadDist_s < 0.0f || mCryTimer > 0.0f)
        return false;

    auto* actor = mActor;
    const auto pos = actor->getMtx().getTranslation();
    if ((pos - *getEnemyTargetPos(actor)).squaredLength() < sead::Mathf::square(*mNoCryDist_s))
        return false;
    if (!combatActorHasWatchmanEquipWeapon(actor))
        return false;
    if (*mRandomCryInterval_s > 0 && mCryInterval <= 0.0f)
        return true;

    auto* awareness = actor->getAwareness();
    if (!awareness)
        return false;
    IsEnemyOrAwarenessSearchTargetFilter filter;
    while (auto* source = awareness->getSourcePool().getNextSource(&filter)) {
        if (source->getDistance() < *mSpreadDist_s) {
            ksys::act::ActorLinkConstDataAccess target;
            ksys::act::acquireActor(&source->getTargetLink(), &target);
            if (target.hasTag(ksys::act::tags::EnemyHornTarget) && !target.checkFlag2(25) &&
                !target.checkFlag2(26) && !uking::act::Enemy::testEnemyFlagsMaybe(target, 0x10000))
                return true;
        }
    }
    return false;
}

bool EnemyRecognizeTargetBase::shouldSummon() const {
    return false;
}

bool EnemyRecognizeTargetBase::summon() {
    return true;
}

void EnemyRecognizeTargetBase::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyRecognizeTargetBase::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCryInterval_s, "CryInterval");
    getStaticParam(&mRandomCryInterval_s, "RandomCryInterval");
    getStaticParam(&mRandomCryIntervalMax_s, "RandomCryIntervalMax");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mNoCryDist_s, "NoCryDist");
}

}  // namespace uking::ai
