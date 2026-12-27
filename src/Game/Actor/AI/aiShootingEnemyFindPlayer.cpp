#include "Game/Actor/AI/aiShootingEnemyFindPlayer.h"

#include "Game/Actor/AI/aiEnemyHide.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

// NON_MATCHING: the vtable address calculation is scheduled after the first parameter clears.
ShootingEnemyFindPlayer::ShootingEnemyFindPlayer(const InitArg& arg)
    : SimpleShootingEnemyFindPlayer(arg) {}

ShootingEnemyFindPlayer::~ShootingEnemyFindPlayer() = default;

bool ShootingEnemyFindPlayer::init_(sead::Heap* heap) {
    return SimpleShootingEnemyFindPlayer::init_(heap);
}

void ShootingEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleShootingEnemyFindPlayer::enter_(params);
}

bool ShootingEnemyFindPlayer::canStartHideFromPlayer() const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;
    auto* target = getEnemyTargetLink(enemy);
    if (!target || !ksys::act::isPlayerProfile(target))
        return false;

    const auto pos = enemy->getMtx().getTranslation();
    const auto distance = (pos - *getEnemyTargetPos(enemy)).length();
    const auto* level = enemy->getParam()->getRes().mGParamList->getEnemyLevel();
    if (!level || !level->mIsHideArrowAttack.ref())
        return false;
    return distance >= *mHideStartDistMin_s && distance <= *mHideStartDistMax_s &&
           collectEnemyHideLinkPos(enemy, nullptr);
}

void ShootingEnemyFindPlayer::changeToHideChild() {
    ksys::act::ai::InlineParamPack pack;
    const auto pos = *getEnemyTargetPos(mActor);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("隠れる", &pack);
}

void ShootingEnemyFindPlayer::changeToCannotHideChild() {
    ksys::act::ai::InlineParamPack pack;
    const auto pos = *getEnemyTargetPos(mActor);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("隠れられない", &pack);
}

bool ShootingEnemyFindPlayer::tryChangeToDangerAvoid() {
    if (isCurrentChild("危険回避"))
        return false;

    mDangerLink.reset();
    auto* link = findNearbyAwareTarget(*mExplosivesAvoidDist_s + 5.0f, *mExplosivesAvoidSpeed_s,
                                       *mExplosivesAvoidAng_s, mActor, true);
    if (!link->hasProc())
        return false;
    mDangerLink = *link;
    changeToDangerAvoid();
    return true;
}

void ShootingEnemyFindPlayer::changeToDangerAvoid() {
    if (!mDangerLink.hasProc())
        return;

    ksys::act::ai::InlineParamPack pack;
    const auto pos = uking::act::getLinkAttentionPos(&mDangerLink);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("危険回避", &pack);
}

bool ShootingEnemyFindPlayer::isThreatening() const {
    return isCurrentChild("威嚇") && canThreaten();
}

// NON_MATCHING: the final test for actions 6 and 7 is folded into a comparison against 6
// rather than 7.
bool ShootingEnemyFindPlayer::canThreaten() const {
    auto* combat = sead::DynamicCast<uking::act::CombatActor>(mActor);
    if (!combat)
        return false;
    const auto slot = *mWeaponIdx_s;
    auto* weapon =
        sead::DynamicCast<uking::act::Weapon>(combat->getWeapons()->getEquippedWeapon(slot));
    if (!weapon || !weapon->isBow())
        return true;
    if (weapon->mModelEffectState == 1 || weapon->mModelEffectState == 2)
        return false;
    return weapon->mAction != 6 && weapon->mAction != 7;
}

void ShootingEnemyFindPlayer::leave_() {
    SimpleShootingEnemyFindPlayer::leave_();
}

void ShootingEnemyFindPlayer::loadParams_() {
    SimpleShootingEnemyFindPlayer::loadParams_();
    getStaticParam(&mReHideTime_s, "ReHideTime");
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getStaticParam(&mHideStartDistMin_s, "HideStartDistMin");
    getStaticParam(&mHideStartDistMax_s, "HideStartDistMax");
}

}  // namespace uking::ai
