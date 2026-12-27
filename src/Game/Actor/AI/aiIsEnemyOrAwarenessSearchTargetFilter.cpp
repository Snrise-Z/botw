#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"

#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

bool IsEnemyOrAwarenessSearchTargetFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    auto* link = &source->getTargetLink();
    return ksys::act::isEnemyProfile(link) ||
           ksys::act::hasTag(link, ksys::act::tags::AwarenessEnemySearchTarget);
}

}  // namespace uking::ai
