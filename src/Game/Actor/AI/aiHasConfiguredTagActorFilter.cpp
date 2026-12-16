#include "Game/Actor/AI/aiHasConfiguredTagActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

bool HasConfiguredTagActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    // The original does not check whether the actor could be acquired; hasTag() fails for a
    // missing actor anyway.
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source->getTargetLink(), &accessor);
    return accessor.hasTag(mTag.cstr());
}

}  // namespace uking::ai
