#include "Game/Actor/AI/behaviorChangeEnableNearTrigger.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actSchedule.h"

namespace uking::behavior {

ChangeEnableNearTrigger::ChangeEnableNearTrigger(const InitArg& arg) : Behavior(arg) {}

ChangeEnableNearTrigger::~ChangeEnableNearTrigger() = default;

bool ChangeEnableNearTrigger::init_(sead::Heap* heap) {
    return true;
}

void ChangeEnableNearTrigger::enter() {
    if (auto* schedule = mActor->getSchedule()) {
        mWasTerrorActive = schedule->mIsTerrorActive;
        schedule->mIsTerrorActive = !*mEnable;
    }
}

void ChangeEnableNearTrigger::calc() {}

// NON_MATCHING: the saved state is tested first; the two schedule null checks are not merged.
void ChangeEnableNearTrigger::leave() {
    if (!*mIsRestoreWhenLeave)
        return;
    if (mWasTerrorActive) {
        if (auto* schedule = mActor->getSchedule())
            schedule->mIsTerrorActive = false;
    } else {
        if (auto* schedule = mActor->getSchedule())
            schedule->mIsTerrorActive = true;
    }
}

void ChangeEnableNearTrigger::loadParams() {
    getBool(&mEnable, "Enable");
    getBool(&mIsRestoreWhenLeave, "IsRestoreWhenLeave");
}

}  // namespace uking::behavior
