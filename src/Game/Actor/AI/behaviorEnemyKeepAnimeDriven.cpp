#include "Game/Actor/AI/behaviorEnemyKeepAnimeDriven.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::behavior {

EnemyKeepAnimeDriven::EnemyKeepAnimeDriven(const InitArg& arg) : Behavior(arg) {}

bool EnemyKeepAnimeDriven::init_(sead::Heap*) {
    return true;
}

void EnemyKeepAnimeDriven::enter() {
    mChangedBone = false;
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    const auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (enemy && enemy->mInterestTargetFlags.isOnBit(20) && !as_list->mAnimDrivenBone.isValid()) {
        as_list->setAnimDrivenBoneName(mTransBoneName);
        mChangedBone = true;
    }
}

void EnemyKeepAnimeDriven::calc() {}

void EnemyKeepAnimeDriven::leave() {
    auto* as_list = mActor->getASList();
    if (mChangedBone && as_list)
        as_list->updateBoneIndex();
}

void EnemyKeepAnimeDriven::loadParams() {
    getString(&mTransBoneName, "TransBoneName");
}

}  // namespace uking::behavior
