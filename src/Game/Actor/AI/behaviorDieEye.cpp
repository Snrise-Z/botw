#include "Game/Actor/AI/behaviorDieEye.h"

#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

DieEye::DieEye(const InitArg& arg) : Behavior(arg) {}

bool DieEye::init_(sead::Heap* heap) {
    return true;
}

void DieEye::calc() {}

void DieEye::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        auto& lids = enemy->getEyeLidBones();
        if (lids.mPhaseTimer <= 0.0f)
            act::unbindEnemyEyeLidBones(&lids);
        else
            lids.mUnbindPending = true;
    }
}

void DieEye::loadParams() {
    getString(&mLeftEyeLidName, "LeftEyeLidName");
    getString(&mRightEyeLidName, "RightEyeLidName");
    getVec3Static(&mCloseOffset, "CloseOffset");
}

}  // namespace uking::behavior
