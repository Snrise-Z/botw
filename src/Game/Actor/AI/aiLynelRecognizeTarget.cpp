#include "Game/Actor/AI/aiLynelRecognizeTarget.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LynelRecognizeTarget::LynelRecognizeTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelRecognizeTarget::~LynelRecognizeTarget() = default;

bool LynelRecognizeTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelRecognizeTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void LynelRecognizeTarget::changeToBattle() {
    auto* actor = mActor;
    actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(actor), "TargetPos", -1);
    changeChild("戦闘", &pack);
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.setBit(1);
}

inline void LynelRecognizeTarget::changeWithTargetPos(const char* name) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild(name, &pack);
}

void LynelRecognizeTarget::changeToAlert() {
    mForceBattleStartTimer.reset(static_cast<f32>(*mForceBattleStartTime_s));
    mTiredTimer.reset(0.0f);
    changeWithTargetPos("警戒");
}

void LynelRecognizeTarget::changeToObserve() {
    mForceBattleStartTimer.reset(static_cast<f32>(*mForceBattleStartTime_s));
    mTiredTimer.reset(0.0f);
    changeWithTargetPos("観察");
}

void LynelRecognizeTarget::changeToNoticeChild() {
    mTiredTimer.reset(0.0f);
    changeWithTargetPos("気づき");
}

void LynelRecognizeTarget::changeToBattleStartChild() {
    auto* actor = mActor;
    actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(actor), "TargetPos", -1);
    changeChild("戦闘開始", &pack);
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.setBit(1);
}

static f32 getAlertRadius(ksys::act::Actor* actor) {
    auto* awareness = actor->getAwareness();
    if (!awareness)
        return 5.0f;
    ksys::act::AwarenessSightSensorParam param;
    if (auto* sensor = awareness->mSightSensor)
        sensor->getParam(&param);
    return param.mAlertRadius;
}

bool LynelRecognizeTarget::shouldChangeToReturnChild() const {
    const bool returning_or_tired = ((isCurrentChild("観察") || isCurrentChild("警戒")) &&
                                     mTiredTimer.getValue() >= static_cast<f32>(*mTiredTime_s)) ||
                                    isCurrentChild("帰還");
    if (!returning_or_tired)
        return false;
    if (mSuspicionPoints > 0)
        return false;

    auto* actor = mActor;
    const auto& target = *getEnemyTargetPos(actor);
    sead::Vector3f home;
    actor->getHomePos(&home);

    const auto radius = getAlertRadius(actor);
    const auto delta = home - target;
    return sead::Mathf::sqrt(delta.x * delta.x + delta.z * delta.z) > radius &&
           !(*mLynelAIFlags_a & 0x10);
}

void LynelRecognizeTarget::changeToReturnChild() {
    sead::Vector3f home;
    mActor->getHomePos(&home);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(home, "TargetPos", -1);
    changeChild("帰還", &pack);
}

void LynelRecognizeTarget::changeToForcedBattleStartChild() {
    auto* actor = mActor;
    actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(actor), "TargetPos", -1);
    changeChild("強制戦闘開始", &pack);
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.setBit(1);
}

void LynelRecognizeTarget::leave_() {
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
    mActor->requestNoticeUIState(0, 0.0f);
}

void LynelRecognizeTarget::loadParams_() {
    getStaticParam(&mAttensionStartPoint_s, "AttensionStartPoint");
    getStaticParam(&mObserveEndPoint_s, "ObserveEndPoint");
    getStaticParam(&mDrawnWeaponPoint_s, "DrawnWeaponPoint");
    getStaticParam(&mWeaponAimPoint_s, "WeaponAimPoint");
    getStaticParam(&mAttackPoint_s, "AttackPoint");
    getStaticParam(&mDashPoint_s, "DashPoint");
    getStaticParam(&mAppPoint_s, "AppPoint");
    getStaticParam(&mHorseRidePoint_s, "HorseRidePoint");
    getStaticParam(&mDamagePoint_s, "DamagePoint");
    getStaticParam(&mTrickedMaskPoint_s, "TrickedMaskPoint");
    getStaticParam(&mBombPoint_s, "BombPoint");
    getStaticParam(&mAimPoint_s, "AimPoint");
    getStaticParam(&mNearDistPoint_s, "NearDistPoint");
    getStaticParam(&mMiddleDistPoint_s, "MiddleDistPoint");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mTiredPoint_s, "TiredPoint");
    getStaticParam(&mForceBattleStartTime_s, "ForceBattleStartTime");
    getStaticParam(&mNearDistance_s, "NearDistance");
    getStaticParam(&mFarDistance_s, "FarDistance");
    getStaticParam(&mAimAngle_s, "AimAngle");
    getMapUnitParam(&mIsNearCreate_m, "IsNearCreate");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
    getAITreeVariable(&mLynelAreaAlarmPoint_a, "LynelAreaAlarmPoint");
}

}  // namespace uking::ai
