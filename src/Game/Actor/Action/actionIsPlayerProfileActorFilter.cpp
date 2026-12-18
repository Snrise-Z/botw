#include "Game/Actor/Action/actionIsPlayerProfileActorFilter.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

IsPlayerProfileActorFilter::~IsPlayerProfileActorFilter() = default;

bool IsPlayerProfileActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source->getTargetLink(), &accessor);
    return accessor.isPlayerProfile();
}

}  // namespace uking::action
