#include "Game/Actor/AI/aiIsFlyingBalloonActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

bool IsFlyingBalloonActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source->getTargetLink(), &accessor);
    return accessor.isFlyingBalloon();
}

}  // namespace uking::ai
