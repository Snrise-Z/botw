#include "Game/Actor/AI/behaviorHideLifeGage.h"
#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

HideLifeGage::HideLifeGage(const InitArg& arg) : Behavior(arg) {}

HideLifeGage::~HideLifeGage() = default;

bool HideLifeGage::init_(sead::Heap*) {
    return true;
}

void HideLifeGage::enter() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        mSavedLifeGageState = enemy->mLifeGageState;
        enemy->mLifeGageState = 1;
    }
}

void HideLifeGage::calc() {}

void HideLifeGage::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->mLifeGageState = mSavedLifeGageState;
}

void HideLifeGage::loadParams() {}

}  // namespace uking::behavior
