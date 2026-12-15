#include "Game/Actor/AI/aiTargetClimbSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

TargetClimbSelect::TargetClimbSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetClimbSelect::~TargetClimbSelect() = default;

bool TargetClimbSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

/// Returns whether the actor's enemy target is the player and that player is currently climbing.
static bool isPlayerClimbing(ksys::act::Actor* actor) {
    auto* link = getEnemyTargetLink(actor);
    if (!link || !ksys::act::isPlayerProfile(link))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&uking::act::PlayerInfo::instance()->getPlayerLink(), &accessor);
    return uking::act::PlayerBase::isClimbingMaybe(accessor);
}

void TargetClimbSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isPlayerClimbing(mActor))
        changeChild("対象よじ登り", params);
    else
        changeChild("対象通常", params);
}

void TargetClimbSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;

    if (isCurrentChild("対象通常")) {
        if (isPlayerClimbing(mActor))
            changeChild("対象よじ登り");
    } else if (isCurrentChild("対象よじ登り")) {
        if (!isPlayerClimbing(mActor))
            changeChild("対象通常");
    }
}

void TargetClimbSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetClimbSelect::loadParams_() {}

bool TargetClimbSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetClimbSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
