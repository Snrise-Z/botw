#include "Game/Actor/AI/aiGetItemNormal.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

GetItemNormal::GetItemNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool GetItemNormal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GetItemNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::enableAttClient(mActor, "NoticeDo");
    changeChild("待機");
    mIsFirstGetAttempt = true;
}

void GetItemNormal::calc_() {
    if (isCurrentChild("ゲット"))
        return;

    auto* actor = mActor;
    if (!shouldGetItem())
        return;

    if (uking::act::triggerGetItemDemo(actor, shouldKeepActorAfterGetDemo(), mIsFirstGetAttempt)) {
        ksys::act::disableAttClient(actor, "NoticeDo");
        mIsFirstGetAttempt = false;
        return;
    }

    ksys::act::disableAttClient(mActor, "NoticeDo");
    changeChild("ゲット");
}

void GetItemNormal::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GetItemNormal::loadParams_() {}

bool GetItemNormal::shouldGetItem() {
    auto* actor = mActor;
    return uking::act::isTgtBodyContactingSensorPlayer(actor) ||
           uking::act::hasBodyHitFromPlayer(actor);
}

bool GetItemNormal::shouldKeepActorAfterGetDemo() {
    return false;
}

}  // namespace uking::ai
