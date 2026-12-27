#include "Game/Actor/AI/aiIsFlaggedPreyOrSwarmActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

bool IsFlaggedPreyOrSwarmActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&source->getTargetLink(), &accessor))
        return false;

    return (accessor.checkFlag2(0x1b) || accessor.checkFlag2(0x1a)) &&
           ksys::act::isPreyOrSwarm(accessor);
}

}  // namespace uking::ai
