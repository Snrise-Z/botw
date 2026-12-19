#include "Game/Actor/AI/aiDoubtItemSubTargetSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"

namespace uking::ai {

DoubtItemSubTargetSelect::DoubtItemSubTargetSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DoubtItemSubTargetSelect::~DoubtItemSubTargetSelect() = default;

bool DoubtItemSubTargetSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool DoubtItemSubTargetSelect::isCurrentChildFailed() const {
    return getCurrentChild()->isFailed();
}

bool DoubtItemSubTargetSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DoubtItemSubTargetSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
    if (!links || uking::act::noNoticedActorLinkHasFlags(links, 0x80))
        changeChild("なかった", params);
    else
        changeChild("あった", params);
}

void DoubtItemSubTargetSelect::calc_() {}

void DoubtItemSubTargetSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DoubtItemSubTargetSelect::loadParams_() {}

}  // namespace uking::ai
