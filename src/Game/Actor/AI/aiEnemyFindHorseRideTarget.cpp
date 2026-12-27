#include "Game/Actor/AI/aiEnemyFindHorseRideTarget.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

constexpr u32 cTimerVariation = 5;

f32 randomizeTimer(s32 frames) {
    // The frame count wraps at 32 bits before the signed conversion to float.
    const u32 count = u32(frames) + sead::GlobalRandom::instance()->getU32(cTimerVariation);
    return static_cast<f32>(s32(count));
}

}  // namespace

EnemyFindHorseRideTarget::EnemyFindHorseRideTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyFindHorseRideTarget::~EnemyFindHorseRideTarget() = default;

bool EnemyFindHorseRideTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyFindHorseRideTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mLostTimerMin = *mLostTimer_s;
    mLostTimerMax = s32(u32(mLostTimerMin) + cTimerVariation);
    mLostTimer = randomizeTimer(mLostTimerMin);
    mChaseTimer = randomizeTimer(*mChaseTime_s);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("追跡", &pack);
}

void EnemyFindHorseRideTarget::changeToBattle() {
    mChaseTimer = randomizeTimer(*mChaseTime_s);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘", &params);
}

void EnemyFindHorseRideTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyFindHorseRideTarget::loadParams_() {
    getStaticParam(&mSurpriseAttackPer_s, "SurpriseAttackPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mChaseTime_s, "ChaseTime");
    getStaticParam(&mSurpriseAttackRange_s, "SurpriseAttackRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mAttackTargetSpeed_s, "AttackTargetSpeed");
    getStaticParam(&mReChaseDist_s, "ReChaseDist");
}

}  // namespace uking::ai
