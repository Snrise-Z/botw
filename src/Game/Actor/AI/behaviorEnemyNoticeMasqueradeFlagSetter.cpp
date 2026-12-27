#include "Game/Actor/AI/behaviorEnemyNoticeMasqueradeFlagSetter.h"

#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

EnemyNoticeMasqueradeFlagSetter::EnemyNoticeMasqueradeFlagSetter(const InitArg& arg)
    : Behavior(arg) {}

EnemyNoticeMasqueradeFlagSetter::~EnemyNoticeMasqueradeFlagSetter() = default;

bool EnemyNoticeMasqueradeFlagSetter::init_(sead::Heap* heap) {
    return true;
}

inline void EnemyNoticeMasqueradeFlagSetter::setNoticeFlag(bool on) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mInterestTargetFlags.changeBit(1, on);
}

void EnemyNoticeMasqueradeFlagSetter::enter() {
    if (*mTiming == 0)
        setNoticeFlag(*mIsOn);
}

void EnemyNoticeMasqueradeFlagSetter::calc() {}

void EnemyNoticeMasqueradeFlagSetter::leave() {
    if (*mTiming == 1)
        setNoticeFlag(*mIsOn);
}

void EnemyNoticeMasqueradeFlagSetter::loadParams() {
    getS32(&mTiming, "Timing");
    getBool(&mIsOn, "IsOn");
}

}  // namespace uking::behavior
