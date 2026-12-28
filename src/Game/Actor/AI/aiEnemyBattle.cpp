#include "Game/Actor/AI/aiEnemyBattle.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyBattle::EnemyBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyBattle::loadParams_() {
    getStaticParam(&mRetFrmGrdAtkTimer_s, "RetFrmGrdAtkTimer");
    getStaticParam(&mRetFrmGrdAtkPrcTimer_s, "RetFrmGrdAtkPrcTimer");
    getStaticParam(&mRetFrmDmgAtkTimer_s, "RetFrmDmgAtkTimer");
    getStaticParam(&mGlobalNoAtkTime_s, "GlobalNoAtkTime");
    getStaticParam(&mGlobalNoAtkTimeRnd_s, "GlobalNoAtkTimeRnd");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mDisplayCheckRadius_s, "DisplayCheckRadius");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
    getStaticParam(&mIsCheckLineReachable_s, "IsCheckLineReachable");
}

bool EnemyBattle::isTargetInLargeDamage() {
    ksys::act::ActorLinkConstDataAccess target;
    ksys::act::acquireActor(getTargetLink(), &target);
    return act::PlayerBase::isLargeDamageActive(target);
}

void EnemyBattle::changeToBattlePrepare() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f pos;
    getTargetPos(&pos);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("戦闘準備", &pack);
}

// NON_MATCHING: The dummy link path shares the return with the direct path instead of a tail call.
ksys::act::BaseProcLink* EnemyBattle::getTargetLink() {
    if (auto* link = getEnemyTargetLink(mActor))
        return link;
    return &ksys::act::getDummyBaseProcLink();
}

void EnemyBattle::getTargetPos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess target;
    ksys::act::acquireActor(getTargetLink(), &target);
    target.getActorMtx().getTranslation(*pos);
}

}  // namespace uking::ai
