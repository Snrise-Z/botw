#include "Game/Actor/AI/aiIsNotLivingOrEnemyRaceSearchTargetFilter.h"

#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

bool IsNotLivingOrEnemyRaceSearchTargetFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;
    return ksys::act::isNotLivingCreature(&source->getTargetLink()) ||
           IsEnemyRaceSearchTargetFilter::isMatch(source);
}

}  // namespace uking::ai
