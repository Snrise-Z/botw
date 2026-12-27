#include "Game/Actor/AI/aiEnemyDemoSumonRecgTgt.h"

#include "Game/Actor/actEnemy.h"

namespace uking::ai {

EnemyDemoSumonRecgTgt::EnemyDemoSumonRecgTgt(const InitArg& arg) : EnemyRecognizeTargetBase(arg) {}

EnemyDemoSumonRecgTgt::~EnemyDemoSumonRecgTgt() = default;

bool EnemyDemoSumonRecgTgt::init_(sead::Heap* heap) {
    return EnemyRecognizeTargetBase::init_(heap);
}

void EnemyDemoSumonRecgTgt::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRecognizeTargetBase::enter_(params);
}

void EnemyDemoSumonRecgTgt::leave_() {
    EnemyRecognizeTargetBase::leave_();
}

void EnemyDemoSumonRecgTgt::loadParams_() {
    EnemyRecognizeTargetBase::loadParams_();
    getStaticParam(&mOnlyOne_s, "OnlyOne");
    getStaticParam(&mIsBroadCastOnlyOne_s, "IsBroadCastOnlyOne");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mEntryPoint_s, "EntryPoint");
}

bool EnemyDemoSumonRecgTgt::shouldSummon() const {
    if (!*mOnlyOne_s)
        return true;
    const auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    return enemy && enemy->mInterestTargetFlags.isOffBit(9);
}

}  // namespace uking::ai
