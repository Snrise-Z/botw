#include "Game/Actor/Player/AI/aiPlayerCamera.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RuneMgr.h"
#include "Game/UI/uiUtils.h"

namespace uking::ai {

PlayerCamera::PlayerCamera(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool PlayerCamera::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PlayerCamera::enter_(ksys::act::ai::InlineParamPack* params) {
    if (hasPendingChildChange())
        changeChild(mPendingChildIdx);
    else
        changeChild("通常");
}

// NON_MATCHING: the two stores that build each sead::SafeString temporary are emitted separately
// instead of as a pair; the calls, branches and values are identical.
void PlayerCamera::calc_() {
    if (handlePendingChildChange())
        return;

    if (isCurrentChild("通常") && uking::ui::isSheikahCameraModeActive()) {
        changeChild("自撮り");
    } else if (isCurrentChild("自撮り") && !uking::ui::isSheikahCameraModeActive()) {
        static_cast<uking::act::Player*>(mActor)->putAwayCurrentEquipment(false, false);
        changeChild("通常");
    }
}

void PlayerCamera::leave_() {
    uking::RuneMgr::instance()->setHandled();
}

bool PlayerCamera::isFinished() const {
    auto* player = static_cast<uking::act::PlayerBase*>(mActor);
    if (!player->runeMgrCheckIsCameraSelected() && !uking::ui::return0())
        return true;

    if (uking::act::isCameraRuneViewfinderActiveMaybe(mActor) ||
        static_cast<uking::act::Player*>(mActor)->isGrabPouchUpperASActiveImpl())
        return true;

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return false;
    return true;
}

bool PlayerCamera::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
