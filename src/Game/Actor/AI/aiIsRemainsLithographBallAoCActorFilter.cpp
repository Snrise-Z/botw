#include "Game/Actor/AI/aiIsRemainsLithographBallAoCActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

bool IsRemainsLithographBallAoCActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source->getTargetLink(), &accessor);
    return accessor.getName().findIndex("DgnObj_RemainsLithograghBall_AoC") != -1;
}

}  // namespace uking::ai
