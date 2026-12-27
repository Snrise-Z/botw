#include "Game/Actor/AI/behaviorCloseEye.h"

#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

CloseEye::CloseEye(const InitArg& arg) : Behavior(arg) {}

bool CloseEye::init_(sead::Heap* heap) {
    return true;
}

void CloseEye::calc() {}

void CloseEye::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        auto& lids = enemy->getEyeLidBones();
        if (lids.mPhaseTimer <= 0.0f)
            act::unbindEnemyEyeLidBones(&lids);
        else
            lids.mUnbindPending = true;
    }
}

void CloseEye::loadParams() {
    getString(&mLeftEyeLidName, "LeftEyeLidName");
    getString(&mRightEyeLidName, "RightEyeLidName");
    getVec3Static(&mCloseOffset, "CloseOffset");
}

}  // namespace uking::behavior
