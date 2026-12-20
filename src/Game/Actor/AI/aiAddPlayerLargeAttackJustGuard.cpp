#include "Game/Actor/AI/aiAddPlayerLargeAttackJustGuard.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

AddPlayerLargeAttackJustGuard::AddPlayerLargeAttackJustGuard(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

bool AddPlayerLargeAttackJustGuard::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AddPlayerLargeAttackJustGuard::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("行動");
}

void AddPlayerLargeAttackJustGuard::calc_() {
    ksys::act::BaseProcLink* target_link = getEnemyTargetLink(getActor());
    auto* player_info = uking::act::PlayerInfo::instance();
    if (!target_link || !player_info)
        return;

    // Only react while the enemy's target is the player.
    if (*target_link != player_info->getPlayerLink())
        return;

    bool is_cut_turn_active;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        is_cut_turn_active = uking::act::PlayerBase::isCutTurnActiveMaybe(accessor);
    }
    if (!is_cut_turn_active)
        return;

    if (!getCurrentChild()->isChangeable())
        return;

    // The player is performing a large attack the actor may just-guard.
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsPlayerLargeAttackJustGuard);
}

void AddPlayerLargeAttackJustGuard::leave_() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsPlayerLargeAttackJustGuard);
}

bool AddPlayerLargeAttackJustGuard::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool AddPlayerLargeAttackJustGuard::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool AddPlayerLargeAttackJustGuard::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void AddPlayerLargeAttackJustGuard::loadParams_() {}

}  // namespace uking::ai
