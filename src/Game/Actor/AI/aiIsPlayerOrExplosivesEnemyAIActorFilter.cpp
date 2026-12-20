#include "Game/Actor/AI/aiIsPlayerOrExplosivesEnemyAIActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

bool IsPlayerOrExplosivesEnemyAIActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    auto* link = &source->getTargetLink();
    ksys::act::ActorLinkConstDataAccess accessor;
    bool is_match = false;
    if (ksys::act::acquireActor(link, &accessor)) {
        is_match = ksys::act::isPlayerProfile(accessor) ||
                   ksys::act::hasTag(link, ksys::act::tags::ExplosivesEnemyAI);
    }
    return is_match;
}

}  // namespace uking::ai
