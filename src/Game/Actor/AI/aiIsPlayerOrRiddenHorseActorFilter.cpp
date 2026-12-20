#include "Game/Actor/AI/aiIsPlayerOrRiddenHorseActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

IsPlayerOrRiddenHorseActorFilter::IsPlayerOrRiddenHorseActorFilter() = default;

IsPlayerOrRiddenHorseActorFilter::~IsPlayerOrRiddenHorseActorFilter() = default;

bool IsPlayerOrRiddenHorseActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    auto* link = &source->getTargetLink();
    if (!link->hasProc())
        return false;
    if (ksys::act::isPlayerProfile(link))
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);

    if (const auto* rideable = ksys::act::acc::getHorseOptions(accessor)) {
        if ((rideable->getProcLink().mRideState & 0xff) == 1)
            return true;
    }
    return false;
}

}  // namespace uking::ai
