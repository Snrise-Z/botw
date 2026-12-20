#include "Game/Actor/AI/aiAwnSeal.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AwnSeal::AwnSeal(const InitArg& arg) : EnemyNormal(arg) {}

AwnSeal::~AwnSeal() = default;

bool AwnSeal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void AwnSeal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);

    mSealedChild = getCurrentChild();

    if (auto* awareness = getActor()->getAwareness()) {
        mEnabledSensorMask = 0;
        if (awareness->mSightSensor && awareness->mSightSensor->isEnabled())
            mEnabledSensorMask |= 1;
        if (awareness->mHearingSensor && awareness->mHearingSensor->isEnabled())
            mEnabledSensorMask |= 2;
        if (awareness->mSenseSensor && awareness->mSenseSensor->isEnabled())
            mEnabledSensorMask |= 4;
        if (awareness->mWorrySensor && awareness->mWorrySensor->isEnabled())
            mEnabledSensorMask |= 8;
    }

    if (auto* awareness = getActor()->getAwareness()) {
        if (*mSealedSight_s)
            awareness->disableSensor(0);
        if (*mSealedHearing_s)
            awareness->disableSensor(1);
        if (*mSealedTerror_s)
            awareness->disableSensor(2);
        if (*mSealedWorry_s)
            awareness->disableSensor(3);
    }
}

void AwnSeal::calc_() {
    EnemyNormal::calc_();

    auto* child = getCurrentChild();
    if (mSealedChild != child) {
        if (auto* awareness = getActor()->getAwareness()) {
            if (*mSealedSight_s)
                awareness->disableSensor(0);
            if (*mSealedHearing_s)
                awareness->disableSensor(1);
            if (*mSealedTerror_s)
                awareness->disableSensor(2);
            if (*mSealedWorry_s)
                awareness->disableSensor(3);
        }

        mSealedChild = child;
    }
}

void AwnSeal::leave_() {
    EnemyNormal::leave_();

    if (auto* awareness = getActor()->getAwareness()) {
        if (*mSealedSight_s && (mEnabledSensorMask & 1))
            awareness->disableSensor(0);
        if (*mSealedHearing_s && (mEnabledSensorMask & 2))
            awareness->disableSensor(1);
        if (*mSealedTerror_s && (mEnabledSensorMask & 4))
            awareness->disableSensor(2);
        if (*mSealedWorry_s && (mEnabledSensorMask & 8))
            awareness->disableSensor(3);
    }
}

void AwnSeal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mSealedSight_s, "SealedSight");
    getStaticParam(&mSealedHearing_s, "SealedHearing");
    getStaticParam(&mSealedTerror_s, "SealedTerror");
    getStaticParam(&mSealedWorry_s, "SealedWorry");
}

}  // namespace uking::ai
