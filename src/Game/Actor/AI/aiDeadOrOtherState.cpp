#include "Game/Actor/AI/aiDeadOrOtherState.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DeadOrOtherState::DeadOrOtherState(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool DeadOrOtherState::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DeadOrOtherState::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32* life = mActor->getLife();
    if (life && *life <= 0)
        changeChild("死亡");
    else
        changeChild("その他");
}

void DeadOrOtherState::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DeadOrOtherState::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("死亡"))
            callDeleteAndCreateDropAndEmit(mActor, 0);
        setFinished();
    }
}

bool DeadOrOtherState::isFinished() const {
    if (isCurrentChild("死亡"))
        return mFlags.isOn(Flag::Finished);

    return mFlags.isOn(Flag::Finished) || getCurrentChild()->isFinished();
}

bool DeadOrOtherState::isFailed() const {
    if (isCurrentChild("死亡"))
        return mFlags.isOn(Flag::Failed);

    return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
}

void DeadOrOtherState::loadParams_() {}

}  // namespace uking::ai
