#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetNotSpAttackingFilter.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

bool IsEnemyRaceSearchTargetNotSpAttackingFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source->getTargetLink(), &accessor);
    if (uking::act::PlayerBase::getSpAttackTarget(accessor).hasProcById(mActor))
        return false;
    return IsEnemyRaceSearchTargetFilter::isMatch(source);
}

}  // namespace uking::ai
