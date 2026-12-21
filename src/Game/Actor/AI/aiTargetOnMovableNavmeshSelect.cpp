#include "Game/Actor/AI/aiTargetOnMovableNavmeshSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetOnMovableNavmeshSelect::TargetOnMovableNavmeshSelect(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

TargetOnMovableNavmeshSelect::~TargetOnMovableNavmeshSelect() = default;

bool TargetOnMovableNavmeshSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool TargetOnMovableNavmeshSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool TargetOnMovableNavmeshSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetOnMovableNavmeshSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(getEnemyTargetLinkOrEmpty(mActor), &accessor);
    if (ksys::act::acc::canReachTargetOnNavMesh(accessor, *mCheckDist_s, *mOnStopCheckDist_s,
                                                mActor))
        changeChild("ナビメッシュ内", params);
    else
        changeChild("ナビメッシュ外", params);
}

// The target can only be tracked between the two distances, so switching in and out of the
// "outside the nav mesh" child repeats the reachability test that enter_() performs.
void TargetOnMovableNavmeshSelect::calc_() {
    if (!getCurrentChild()->isChangeable())
        return;

    if (isCurrentChild("ナビメッシュ外")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(getEnemyTargetLinkOrEmpty(mActor), &accessor);
        if (ksys::act::acc::canReachTargetOnNavMesh(accessor, *mCheckDist_s, *mOnStopCheckDist_s,
                                                    mActor))
            changeChild("ナビメッシュ内", nullptr);
    } else {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(getEnemyTargetLinkOrEmpty(mActor), &accessor);
        if (!ksys::act::acc::canReachTargetOnNavMesh(accessor, *mCheckDist_s, *mOnStopCheckDist_s,
                                                     mActor))
            changeChild("ナビメッシュ外", nullptr);
    }
}

void TargetOnMovableNavmeshSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetOnMovableNavmeshSelect::loadParams_() {
    getStaticParam(&mCheckDist_s, "CheckDist");
    getStaticParam(&mOnStopCheckDist_s, "OnStopCheckDist");
}

}  // namespace uking::ai
