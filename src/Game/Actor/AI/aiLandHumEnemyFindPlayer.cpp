#include "Game/Actor/AI/aiLandHumEnemyFindPlayer.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

LandHumEnemyFindPlayer::LandHumEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

// NON_MATCHING: after releasing both links, D1 tail-calls the out-of-line EnemyBaseFindPlayer
// destructor and D0 calls it before deletion. It only forwards to Ai, called directly originally.
LandHumEnemyFindPlayer::~LandHumEnemyFindPlayer() = default;

void LandHumEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseFindPlayer::enter_(params);
}

bool LandHumEnemyFindPlayer::changeToAvoidDangerChild() {
    if (isCurrentChild("危険回避"))
        return false;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;
    const auto* level = enemy->getParam()->getRes().mGParamList->getEnemyLevel();
    if (!level || !level->mIsKickBomb.ref())
        return false;

    mDangerLink.reset();
    auto* link = findNearbyAwareTarget(*mExplosivesAvoidDist_s, *mExplosivesAvoidSpeed_s,
                                       *mExplosivesAvoidAng_s, mActor, true);
    if (!link->hasProc())
        return false;
    mDangerLink = *link;
    if (mDangerLink.hasProc()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addActor(mDangerLink, "TargetActor", -1);
        changeChild("危険回避", &pack);
    }
    return true;
}

void LandHumEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
}

void LandHumEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getStaticParam(&mChemicalSearchDist_s, "ChemicalSearchDist");
    getStaticParam(&mNoSearchDist_s, "NoSearchDist");
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mChemicalActionDist_s, "ChemicalActionDist");
    getStaticParam(&mThrowWeaponPer_s, "ThrowWeaponPer");
    getStaticParam(&mThrowWeaponDist_s, "ThrowWeaponDist");
    getStaticParam(&mNoChemSearchWpIdx_s, "NoChemSearchWpIdx");
    getStaticParam(&mNoBurnWaterDepth_s, "NoBurnWaterDepth");
    getStaticParam(&mNearScaffoldDist_s, "NearScaffoldDist");
    getStaticParam(&mClimbVmin_s, "ClimbVmin");
    getStaticParam(&mClimbVmax_s, "ClimbVmax");
    getStaticParam(&mClimbHmax_s, "ClimbHmax");
}

s32 LandHumEnemyFindPlayer::getWeaponIdx() const {
    return *mWeaponIdx_s;
}

}  // namespace uking::ai
