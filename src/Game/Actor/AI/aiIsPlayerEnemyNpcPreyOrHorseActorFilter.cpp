#include "Game/Actor/AI/aiIsPlayerEnemyNpcPreyOrHorseActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

bool IsPlayerEnemyNpcPreyOrHorseActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source->getTargetLink(), &accessor);

    // The original fetches the profile here even though the checks below do not use it; the
    // call is kept so that the generated code is identical.
    accessor.getProfile();

    return ksys::act::isPlayerProfile(accessor) || ksys::act::isEnemyProfile(accessor) ||
           ksys::act::isNPCProfile(accessor) || ksys::act::isPreyOrSwarm(accessor) ||
           ksys::act::isHorseProfile(accessor);
}

}  // namespace uking::ai
