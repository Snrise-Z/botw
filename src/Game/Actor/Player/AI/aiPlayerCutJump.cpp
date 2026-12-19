#include "Game/Actor/Player/AI/aiPlayerCutJump.h"

#include "Game/Actor/Player/actPlayerBase.h"

namespace uking::ai {

PlayerCutJump::PlayerCutJump(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool PlayerCutJump::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerCutJump::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasPendingChildChange()) {
        changeChild(mPendingChildIdx);
        return;
    }

    if (static_cast<uking::act::PlayerBase*>(mActor)->isParagliderOut())
        changeChild("落下斬り");
    else
        changeChild("ジャンプ斬り");
}

void PlayerCutJump::calc_() {
    handlePendingChildChange();
}

bool PlayerCutJump::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool PlayerCutJump::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool PlayerCutJump::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void PlayerCutJump::loadParams_() {}

}  // namespace uking::ai
