#include "Game/Actor/AI/aiTargetBaitTypeSelect.h"

#include "Game/Actor/actActorLink.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

TargetBaitTypeSelect::TargetBaitTypeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetBaitTypeSelect::~TargetBaitTypeSelect() = default;

void TargetBaitTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToBaitTypeChild(params);
}

void TargetBaitTypeSelect::changeToBaitTypeChild(ksys::act::ai::InlineParamPack* params) {
    auto* link = sead::DynamicCast<uking::ActorLink>(
        *static_cast<uking::ActorLink**>(mTargetBaitActorLink_a));
    if (!link || !link->mProcLink.hasProc()) {
        changeChild("その他", params);
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link->mProcLink, &accessor);
    if (accessor.hasTag(ksys::act::tags::CookInsect))
        changeChild("虫", params);
    else
        changeChild("その他", params);

    link->mProcLink.reset();
}

void TargetBaitTypeSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (getCurrentChild()->isFinished())
            setFinished();
        else
            setFailed();
    }
}

void TargetBaitTypeSelect::loadParams_() {
    getAITreeVariable(&mTargetBaitActorLink_a, "TargetBaitActorLink");
}

bool TargetBaitTypeSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool TargetBaitTypeSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
