#include "Game/Actor/AI/aiIsPlayerPutWeaponOrRemoteBombSearchTargetFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

bool IsPlayerPutWeaponOrRemoteBombSearchTargetFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source->getTargetLink(), &accessor);

    return uking::act::getLinkActorAIBool(&source->getTargetLink(), "IsPlayerPut") ||
           ksys::act::isWeaponProfile(&source->getTargetLink()) ||
           accessor.getName().findIndex("RemoteBomb") != -1;
}

}  // namespace uking::ai
